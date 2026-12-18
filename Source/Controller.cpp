#include "Controller.hpp"

#include <csignal>
#include <exception>
#include <string>
#include <thread>

#include "Actions/AllActions.hpp"
#include "Exception/exception.hpp"
#include "Parser/CommandParser.hpp"

using json = nlohmann::ordered_json;

Controller::Controller(unsigned short port) : server(port)
{
    server.onConnect([this](ClientId client) {
        server.send(client, {{"type", "welcome"}});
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

    int signal = 0;
    sigwait(&signals, &signal);

    server.stop();
    network.join();
}

void Controller::HandleMessage(ClientId client, const json& message)
{
    if (message.is_array() && !message.empty() && message.front().is_array()) {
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
        server.send(client, {{"type", "error"}, {"code", ErrorCodeName(code)},
                             {"reason", reason}, {"command", message}});
    };

    try {
        Command command = ParseCommand(message);

        unsigned int id = CreateAction(part, command)->Execute();
        command.id = id;
        std::string description = DescribeCommand(command);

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
