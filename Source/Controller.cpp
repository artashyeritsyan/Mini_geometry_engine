#include "Controller.hpp"

#include <csignal>
#include <exception>
#include <iostream>
#include <thread>

#include "Actions/AllActions.hpp"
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
    sigset_t signals;
    sigemptyset(&signals);
    sigaddset(&signals, SIGINT);
    sigaddset(&signals, SIGTERM);
    pthread_sigmask(SIG_BLOCK, &signals, nullptr);

    std::thread network([this] { server.run(); });
    std::cout << "Listening on ws://127.0.0.1:" << port << " (Ctrl+C to stop)" << std::endl;

    int signal = 0;
    sigwait(&signals, &signal);

    server.stop();
    network.join();
}

void Controller::HandleMessage(ClientId client, const json& message)
{
    std::cout << "Client " << client << ": " << message << std::endl;

    if (message.is_array() && (message.empty() || message.front().is_array())) {
        for (const json& command : message) {
            HandleCommand(client, command);
        }
        return;
    }

    if (message.is_array()) {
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
        server.send(client, {{"type", "error"}, {"code", ErrorCodeName(ErrorCode::InvalidCommand)},
                             {"reason", "expected a command array, or a text or ping message"}});
    }
}

void Controller::HandleCommand(ClientId client, const json& message)
{
    auto sendError = [&](ErrorCode code, const char* reason) {
        std::cerr << "Client " << client << " error: " << reason << std::endl;
        server.send(client, {{"type", "error"}, {"code", ErrorCodeName(code)},
                             {"reason", reason}, {"command", message}});
    };

    try {
        Command command = ParseCommand(message, part);

        unsigned int id = CreateAction(part, command)->Execute();
        command.id = id;
        std::string description = DescribeCommand(command);

        std::cout << "Client " << client << ": " << description << " -> id " << id << std::endl;
        server.send(client, {{"type", "ok"}, {"id", id}, {"description", description}});
    }
    catch (const EngineException& e) {
        sendError(e.GetCode(), e.what());
    }
    catch (const std::exception& e) {
        sendError(ErrorCode::InternalError, e.what());
    }
    catch (...) {
        sendError(ErrorCode::InternalError, "Unknown error");
    }
}
