#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include <nlohmann/json.hpp>

#include "Network/WebSocketServer.hpp"

class Controller {
public:
    // Throws if the port is already in use.
    explicit Controller(unsigned short port = 8080);

    // Runs the WebSocket server until Ctrl+C.
    void RunProgram();

private:
    void HandleMessage(ClientId client, const nlohmann::ordered_json& message);
    void HandleCommand(ClientId client, const nlohmann::ordered_json& command);

    unsigned short port;
    WebSocketServer server;

    // Sketch sketch;
};

#endif // CONTROLLER_HPP
