#pragma once

#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <nlohmann/json.hpp>

#include <cstdint>
#include <functional>
#include <memory>

class Session;

using ClientId = std::uint64_t;

class WebSocketServer {
public:
    explicit WebSocketServer(unsigned short port);
    ~WebSocketServer();

    void run();   
    void stop(); 

    void onConnect(std::function<void(ClientId)> handler);
    void onDisconnect(std::function<void(ClientId)> handler);
    void onMessage(std::function<void(ClientId, const nlohmann::ordered_json&)> handler);

    void send(ClientId id, const nlohmann::ordered_json& message);
    void broadcast(const nlohmann::ordered_json& message);

private:
    void accept();

    boost::asio::io_context ioc_;
    boost::asio::ip::tcp::acceptor acceptor_;
    std::shared_ptr<Session> session_;
    ClientId clientId_ = 0;
    ClientId nextId_ = 1;

    std::function<void(ClientId)> onConnect_ = [](ClientId) {};
    std::function<void(ClientId)> onDisconnect_ = [](ClientId) {};
    std::function<void(ClientId, const nlohmann::ordered_json&)> onMessage_ =
        [](ClientId, const nlohmann::ordered_json&) {};
};
