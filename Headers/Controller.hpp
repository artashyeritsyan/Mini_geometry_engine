#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include <nlohmann/json.hpp>

#include "Network/WebSocketServer.hpp"
#include "Part.hpp"

class Controller {
public:
    explicit Controller(unsigned short port = 8080);

    void RunProgram();

private:
    void HandleMessage(ClientId client, const nlohmann::ordered_json& message);
    void HandleCommand(ClientId client, const nlohmann::ordered_json& command);

private:
    Part part;

    unsigned short port;
    WebSocketServer server;
};

#endif // CONTROLLER_HPP
