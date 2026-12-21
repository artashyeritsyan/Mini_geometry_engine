#pragma once

#include <nlohmann/json.hpp>

#include <string>


inline std::string ToJsonText(const nlohmann::ordered_json& message) {
    return message.dump(-1, ' ', false, nlohmann::ordered_json::error_handler_t::replace);
}
