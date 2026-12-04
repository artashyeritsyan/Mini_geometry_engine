#include "WebSocketServer.hpp"

#include <csignal>
#include <ctime>
#include <iostream>
#include <thread>

namespace json = boost::json;

int main() try {
    // Block Ctrl+C in all threads, so the loop below can wait for it instead.
    sigset_t signals;
    sigemptyset(&signals);
    sigaddset(&signals, SIGINT);
    sigaddset(&signals, SIGTERM);
    pthread_sigmask(SIG_BLOCK, &signals, nullptr);

    WebSocketServer server(8080);

    server.onConnect([&](ClientId id) {
        std::cout << "Client " << id << " connected" << std::endl;
        server.send(id, {{"type", "welcome"}});
    });
    server.onDisconnect([](ClientId id) {
        std::cout << "Client " << id << " disconnected" << std::endl;
    });
    server.onMessage([&](ClientId id, const json::value& message) {
        std::cout << "Client " << id << ": " << message << std::endl;
        const json::object* object = message.if_object();
        const json::value* type = object ? object->if_contains("type") : nullptr;
        if (type && *type == "ping") server.send(id, {{"type", "pong"}});
    });

    std::thread network([&] { server.run(); });
    std::cout << "Listening on ws://127.0.0.1:8080" << std::endl;

    // Broadcast every 5 seconds until Ctrl+C.
    const timespec interval{5, 0};
    while (sigtimedwait(&signals, nullptr, &interval) == -1) {
        server.broadcast({{"type", "tick"}, {"time", std::time(nullptr)}});
    }

    server.stop();
    network.join();
} catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
}
