#include "Network/WebSocketServer.hpp"

#include "Network/JsonText.hpp"
#include "Network/Session.hpp"

#include <boost/asio/post.hpp>

#include <iostream>

namespace asio = boost::asio;
using json = nlohmann::ordered_json;
using asio::ip::tcp;

// Only the thread in run() touches sessions_, so no mutex or strand is needed.
// Other threads reach it through asio::post.

WebSocketServer::WebSocketServer(unsigned short port)
    : acceptor_(ioc_, tcp::endpoint(asio::ip::address_v4::loopback(), port)) {}

WebSocketServer::~WebSocketServer() = default;

void WebSocketServer::run() {
    accept();
    ioc_.run();
}

void WebSocketServer::stop() { ioc_.stop(); }

void WebSocketServer::onConnect(std::function<void(ClientId)> handler) {
    onConnect_ = std::move(handler);
}

void WebSocketServer::onDisconnect(std::function<void(ClientId)> handler) {
    onDisconnect_ = std::move(handler);
}

void WebSocketServer::onMessage(std::function<void(ClientId, const json&)> handler) {
    onMessage_ = std::move(handler);
}

void WebSocketServer::send(ClientId id, const json& message) {
    auto text = std::make_shared<const std::string>(ToJsonText(message));
    asio::post(ioc_, [this, id, text] {
        auto it = sessions_.find(id);
        if (it != sessions_.end()) it->second->send(text);
    });
}

void WebSocketServer::broadcast(const json& message) {
    auto text = std::make_shared<const std::string>(ToJsonText(message));
    asio::post(ioc_, [this, text] {
        for (auto& entry : sessions_) entry.second->send(text);
    });
}

void WebSocketServer::accept() {
    acceptor_.async_accept([this](boost::system::error_code ec, tcp::socket socket) {
        if (ec) {
            std::cerr << "Accept failed: " << ec.message() << std::endl;
        } else {
            const ClientId id = nextId_++;
            Session::Callbacks callbacks;
            callbacks.onOpen = [this, id](std::shared_ptr<Session> session) {
                sessions_[id] = std::move(session);
                onConnect_(id);
            };
            callbacks.onMessage = [this, id](const json& message) {
                onMessage_(id, message);
            };
            callbacks.onClose = [this, id] {
                sessions_.erase(id);
                onDisconnect_(id);
            };
            std::make_shared<Session>(std::move(socket), std::move(callbacks))->start();
        }
        accept();
    });
}
