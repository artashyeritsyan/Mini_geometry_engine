#pragma once

#include <nlohmann/json.hpp>

#include <string>

// Turns JSON into compact text for sending. dump() throws on invalid UTF-8 by
// default; this replaces bad bytes instead, so an odd error message (e.g. one
// quoting the client's raw input) can't make a send fail.
inline std::string ToJsonText(const nlohmann::ordered_json& message) {
    return message.dump(-1, ' ', false, nlohmann::ordered_json::error_handler_t::replace);
}
