#include "Controller.hpp"

#include <exception>
#include <iostream>
#include <string>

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
    server.run();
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
        const char* reason = "expected a command array, or a text or ping message";
        std::cerr << "Client " << client << " error [InvalidCommand]: " << reason << '\n';
        server.send(client, {{"type", "error"}, {"code", ErrorCodeName(ErrorCode::InvalidCommand)},
                             {"reason", reason}});
    }
}

void Controller::HandleCommand(ClientId client, const json& message)
{
    auto sendError = [&](ErrorCode code, const char* reason) {
        std::cerr << "Client " << client << " error [" << ErrorCodeName(code) << "]: " << reason << '\n';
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
