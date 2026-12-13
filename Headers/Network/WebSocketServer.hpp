#pragma once

#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <nlohmann/json.hpp>

#include <cstdint>
#include <functional>
#include <memory>
#include <unordered_map>

class Session;

using ClientId = std::uint64_t;

class WebSocketServer {
public:
    // Starts listening on 127.0.0.1. Throws if the port is already in use.
    explicit WebSocketServer(unsigned short port);
    ~WebSocketServer();

    void run();   // blocks until stop(); call it from one thread only
    void stop();  // drops all connections; safe to call from any thread

    // Set these before run(). They are called on the thread that runs run().
    void onConnect(std::function<void(ClientId)> handler);
    void onDisconnect(std::function<void(ClientId)> handler);
    void onMessage(std::function<void(ClientId, const nlohmann::ordered_json&)> handler);

    // Safe to call from any thread. Sending to a client that has left does nothing.
    void send(ClientId id, const nlohmann::ordered_json& message);
    void broadcast(const nlohmann::ordered_json& message);

private:
    void accept();

    boost::asio::io_context ioc_;
    boost::asio::ip::tcp::acceptor acceptor_;
    std::unordered_map<ClientId, std::shared_ptr<Session>> sessions_;
    ClientId nextId_ = 1;

    std::function<void(ClientId)> onConnect_ = [](ClientId) {};
    std::function<void(ClientId)> onDisconnect_ = [](ClientId) {};
    std::function<void(ClientId, const nlohmann::ordered_json&)> onMessage_ =
        [](ClientId, const nlohmann::ordered_json&) {};
};
