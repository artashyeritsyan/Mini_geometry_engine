#include "Controller.hpp"

#include <csignal>
#include <iostream>
#include <thread>

#include "Exception/exception.hpp"
#include "Parser/CommandParser.hpp"

using json = nlohmann::ordered_json;

Controller::Controller(unsigned short port) : port(port), server(port)
{
    server.onConnect([this](ClientId client) {
        std::cout << "Client " << client << " connected" << std::endl;
        server.send(client, {{"type", "welcome"}});
    });

    server.onDisconnect([](ClientId client) {
        std::cout << "Client " << client << " disconnected" << std::endl;
    });

    server.onMessage([this](ClientId client, const json& message) {
        HandleMessage(client, message);
    });
}

void Controller::RunProgram()
{
    // Block Ctrl+C in every thread, so this thread can wait for it with sigwait().
    sigset_t signals;
    sigemptyset(&signals);
    sigaddset(&signals, SIGINT);
    sigaddset(&signals, SIGTERM);
    pthread_sigmask(SIG_BLOCK, &signals, nullptr);

    // The server runs in its own thread, and calls the handlers above from it.
    std::thread network([this] { server.run(); });
    std::cout << "Listening on ws://127.0.0.1:" << port << " (Ctrl+C to stop)" << std::endl;

    int signal = 0;
    sigwait(&signals, &signal);

    server.stop();
    network.join();
}

// Called for every valid JSON message from a client. The message can be:
//   {"action": 0, "type": 1, ...}   a command (see Parser/CommandParser.hpp)
//   [ {...}, {...} ]                several commands, e.g. a whole .json file
//   {"type": "text", "text": "hi"}  a free text message, echoed back
//   {"type": "ping"}                answered with {"type": "pong"}
void Controller::HandleMessage(ClientId client, const json& message)
{
    std::cout << "Client " << client << ": " << message << std::endl;

    if (message.is_array()) {
        for (const json& command : message) {
            HandleCommand(client, command);
        }
        return;
    }

    // contains() is false for anything that isn't an object
    if (message.contains("action")) {
        HandleCommand(client, message);
        return;
    }

    const json type = message.contains("type") ? message["type"] : json();
    if (type == "ping") {
        server.send(client, {{"type", "pong"}});
    }
    else if (type == "text") {
        const json text = message.contains("text") ? message["text"] : json("");
        server.send(client, {{"type", "echo"}, {"text", text}});
    }
    else {
        server.send(client, {{"type", "error"},
                             {"reason", "expected a command with \"action\", or a text or ping message"}});
    }
}

void Controller::HandleCommand(ClientId client, const json& message)
{
    try {
        const Command command = ParseCommand(message);
        const std::string description = DescribeCommand(command);
        std::cout << "Client " << client << " command: " << description << std::endl;

        json reply = CommandToJson(command);
        reply["type"] = "parsed";
        reply["description"] = description;
        server.send(client, reply);

        // TODO: run the command on the Sketch, e.g. through the actions in Actions/,
        // and send the result back with server.send(client, ...).
    }
    catch (const EngineException& e) {
        std::cout << "Client " << client << " invalid command: " << e.what() << std::endl;
        server.send(client, {{"type", "error"}, {"reason", e.what()}, {"command", message}});
    }
}
