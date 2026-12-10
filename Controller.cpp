#include "Controller.hpp"

#include <csignal>
#include <iostream>
#include <thread>

#include "Exception/exception.hpp"
#include "Parser/CommandParser.hpp"

namespace json = boost::json;

Controller::Controller(unsigned short port) : port(port), server(port)
{
    server.onConnect([this](ClientId client) {
        std::cout << "Client " << client << " connected" << std::endl;
        server.send(client, {{"type", "welcome"}});
    });

    server.onDisconnect([](ClientId client) {
        std::cout << "Client " << client << " disconnected" << std::endl;
    });

    server.onMessage([this](ClientId client, const json::value& message) {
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
void Controller::HandleMessage(ClientId client, const json::value& message)
{
    std::cout << "Client " << client << ": " << message << std::endl;

    if (const json::array* commands = message.if_array()) {
        for (const json::value& command : *commands) {
            HandleCommand(client, command);
        }
        return;
    }

    const json::object* object = message.if_object();
    if (object && object->contains("action")) {
        HandleCommand(client, message);
        return;
    }

    const json::value* type = object ? object->if_contains("type") : nullptr;
    if (type && *type == "ping") {
        server.send(client, {{"type", "pong"}});
    }
    else if (type && *type == "text") {
        const json::value* text = object->if_contains("text");
        server.send(client, {{"type", "echo"}, {"text", text ? *text : ""}});
    }
    else {
        server.send(client, {{"type", "error"},
                             {"reason", "expected a command with \"action\", or a text or ping message"}});
    }
}

void Controller::HandleCommand(ClientId client, const json::value& json)
{
    try {
        const Command command = ParseCommand(json);
        const std::string description = DescribeCommand(command);
        std::cout << "Client " << client << " command: " << description << std::endl;

        json::object reply = CommandToJson(command);
        reply["type"] = "parsed";
        reply["description"] = description;
        server.send(client, reply);

        // TODO: run the command on the Sketch, e.g. through the actions in Actions/,
        // and send the result back with server.send(client, ...).
    }
    catch (const EngineException& e) {
        std::cout << "Client " << client << " invalid command: " << e.what() << std::endl;
        server.send(client, {{"type", "error"}, {"reason", e.what()}, {"command", json}});
    }
}
