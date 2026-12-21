#include "Network/Session.hpp"

#include "Network/JsonText.hpp"
#include "Parser/CommandParser.hpp"

#include <boost/algorithm/string/predicate.hpp>
#include <boost/asio/buffer.hpp>

#include <cstddef>
#include <exception>
#include <iostream>
#include <utility>

namespace beast = boost::beast;
namespace websocket = beast::websocket;
using json = nlohmann::ordered_json;

namespace {
const char* fileHint = "Use 'file path_to_json' to load a JSON file. Example: file qa/QA04.json";

bool IsJsonPath(const std::string& text)
{
    if (!boost::algorithm::iends_with(text, ".json")) {
        return false;
    }

    return text.find_first_of(" \t") == std::string::npos ||
           text.find_first_of("/\\") != std::string::npos;
}
}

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
            self->callbacks_.onClose();
            return;
        }
        self->callbacks_.onOpen();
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
        message = ParseMessage(text);
    } catch (const std::exception& e) {
        if (IsJsonPath(text)) {
            sendError(ErrorCode::InvalidCommand, fileHint);
        } else {
            sendError(ErrorCode::InvalidCommand, std::string("invalid JSON: ") + e.what());
        }
        return;
    }

    const json& input = message.contains("type") && message["type"] == "text" && message.contains("text")
                      ? message["text"] : message;
    if (input.is_string() && IsJsonPath(input.get_ref<const std::string&>())) {
        sendError(ErrorCode::InvalidCommand, fileHint);
        return;
    }

    // A handler may throw on JSON that is valid but not what it expected.
    // One bad message must not take the server down.
    try {
        callbacks_.onMessage(message);
    } catch (const std::exception&) {
        sendError(ErrorCode::InternalError, "message could not be handled");
    }
}

void Session::sendError(ErrorCode code, const std::string& reason) {
    std::cerr << "WebSocket error [" << ErrorCodeName(code) << "]: " << reason << '\n';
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
