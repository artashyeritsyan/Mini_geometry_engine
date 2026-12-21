#pragma once

#include "Exception/exception.hpp"
#include <boost/asio/ip/tcp.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <nlohmann/json.hpp>

#include <deque>
#include <functional>
#include <memory>
#include <string>

// One client connection. All methods must be called on the io_context thread.
class Session : public std::enable_shared_from_this<Session> {
public:
    struct Callbacks {
        std::function<void()> onOpen;
        std::function<void(const nlohmann::ordered_json&)> onMessage;
        std::function<void()> onClose;  // also releases a failed handshake
    };

    Session(boost::asio::ip::tcp::socket socket, Callbacks callbacks);

    void start();

    void send(std::shared_ptr<const std::string> text);

private:
    void read();
    void write();
    void handleMessage(const std::string& text);
    void sendError(ErrorCode code, const std::string& reason);

    boost::beast::websocket::stream<boost::beast::tcp_stream> ws_;
    boost::beast::flat_buffer buffer_;
    std::deque<std::shared_ptr<const std::string>> writeQueue_;
    Callbacks callbacks_;
};
