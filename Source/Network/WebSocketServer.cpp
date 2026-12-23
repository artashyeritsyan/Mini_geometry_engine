#include "Network/WebSocketServer.hpp"

#include "Network/JsonText.hpp"
#include "Network/Session.hpp"

#include <boost/asio/post.hpp>
#include <boost/asio/signal_set.hpp>

#include <csignal>
#include <iostream>
#include <utility>

namespace asio = boost::asio;
using json = nlohmann::ordered_json;
using asio::ip::tcp;

WebSocketServer::WebSocketServer(unsigned short port)
    : acceptor_(ioc_, tcp::endpoint(asio::ip::address_v4::loopback(), port)) {}

WebSocketServer::~WebSocketServer() = default;

void WebSocketServer::run() {
    asio::signal_set signals(ioc_, SIGINT, SIGTERM);
    signals.async_wait([this](boost::system::error_code ec, int) {
        if (!ec) ioc_.stop();
    });

    accept();
    std::clog << "Server listening on " << acceptor_.local_endpoint() << std::endl;
    ioc_.run();
}

void WebSocketServer::onConnect(std::function<void(ClientId)> handler) {
    onConnect_ = std::move(handler);
}

void WebSocketServer::onMessage(std::function<void(ClientId, const json&)> handler) {
    onMessage_ = std::move(handler);
}

void WebSocketServer::send(ClientId id, const json& message) {
    asio::post(ioc_, [this, id, text = ToJsonText(message)]() mutable {
        if (id != 0 && id == clientId_) {
            session_->send(std::move(text));
        }
    });
}

void WebSocketServer::accept() {
    acceptor_.async_accept([this](boost::system::error_code ec, tcp::socket socket) {
        // Reserve the only connection while the WebSocket handshake is pending.
        if (!ec && !session_) {
            const ClientId id = nextId_++;
            Session::Callbacks callbacks{
                [this, id] {
                    clientId_ = id;
                    onConnect_(id);
                },
                [this, id](const json& message) { onMessage_(id, message); },
                [this] {
                    if (clientId_ != 0) {
                        std::clog << "Client " << clientId_ << " disconnected" << std::endl;
                    }
                    clientId_ = 0;
                    session_.reset();
                }
            };
            session_ = std::make_shared<Session>(std::move(socket), std::move(callbacks));
            session_->start();
        }
        accept();
    });
}
