#include "Network/Session.hpp"

#include "Network/JsonText.hpp"

#include <iostream>
#include <stdexcept>

namespace beast = boost::beast;
namespace websocket = beast::websocket;
using json = nlohmann::ordered_json;

namespace {

// Like Boost.JSON's default. Without a limit, a message such as [[[[...]]]] nested
// millions of levels deep would overflow the stack when it is printed or sent back.
constexpr int MAX_DEPTH = 32;

} // namespace

Session::Session(boost::asio::ip::tcp::socket socket, Callbacks callbacks)
    : ws_(std::move(socket)), callbacks_(std::move(callbacks)) {}

// Every async handler below captures `self`, a shared_ptr to this session.
// That keeps the session alive for as long as an operation is pending.

void Session::start() {
    // Beast has no timeouts by default. These also ping idle clients, so dead
    // connections get noticed.
    ws_.set_option(websocket::stream_base::timeout::suggested(beast::role_type::server));

    ws_.async_accept([self = shared_from_this()](beast::error_code ec) {
        if (ec) {
            std::cerr << "Handshake failed: " << ec.message() << std::endl;
            return;
        }
        self->callbacks_.onOpen(self);
        self->read();
    });
}

void Session::read() {
    // A read is always pending, even when we expect no message: Beast only
    // answers pings and close frames while a read is running.
    ws_.async_read(buffer_, [self = shared_from_this()](beast::error_code ec, std::size_t) {
        if (ec) {
            // Any error, including a normal close, means the connection is over.
            self->callbacks_.onClose();
            return;
        }
        const std::string text = beast::buffers_to_string(self->buffer_.data());
        self->buffer_.consume(self->buffer_.size());  // async_read appends, so clear it
        self->handleMessage(text);
        self->read();
    });
}

void Session::handleMessage(const std::string& text) {
    json message;
    try {
        message = json::parse(text, [](int depth, json::parse_event_t, json&) {
            if (depth > MAX_DEPTH) throw std::runtime_error("too deeply nested");
            return true;
        });
    } catch (const std::exception& e) {  // json::exception, or the depth error above
        std::cerr << "Invalid JSON from client: " << e.what() << std::endl;
        sendError(ErrorCode::InvalidCommand, std::string("invalid JSON: ") + e.what());
        return;
    }

    // A handler may throw on JSON that is valid but not what it expected.
    // One bad message must not take the server down.
    try {
        callbacks_.onMessage(message);
    } catch (const std::exception& e) {
        std::cerr << "Message handler failed: " << e.what() << std::endl;
        sendError(ErrorCode::InternalError, "message could not be handled");
    }
}

void Session::sendError(ErrorCode code, const std::string& reason) {
    const json error = {{"type", "error"}, {"code", ErrorCodeName(code)}, {"reason", reason}};
    send(std::make_shared<const std::string>(ToJsonText(error)));
}

void Session::send(std::shared_ptr<const std::string> text) {
    writeQueue_.push_back(std::move(text));
    // Beast allows one async_write at a time. If the queue wasn't empty, a write
    // is already running and will pick this message up when it finishes.
    if (writeQueue_.size() == 1) write();
}

void Session::write() {
    // The message stays in the queue during the write, because async_write
    // doesn't copy it.
    ws_.async_write(boost::asio::buffer(*writeQueue_.front()),
                    [self = shared_from_this()](beast::error_code ec, std::size_t) {
        if (ec) return;  // the pending read fails too and reports the disconnect
        self->writeQueue_.pop_front();
        if (!self->writeQueue_.empty()) self->write();
    });
}
