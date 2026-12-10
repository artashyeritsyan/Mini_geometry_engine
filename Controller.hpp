#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include "Network/WebSocketServer.hpp"

class Controller {
public:
    // Throws if the port is already in use.
    explicit Controller(unsigned short port = 8080);

    // Runs the WebSocket server until Ctrl+C.
    void RunProgram();

private:
    void HandleMessage(ClientId client, const boost::json::value& message);
    void HandleCommand(ClientId client, const boost::json::value& json);

    unsigned short port;
    WebSocketServer server;

    // Sketch sketch;
};

#endif // CONTROLLER_HPP
