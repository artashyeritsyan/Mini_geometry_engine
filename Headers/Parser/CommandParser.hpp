#ifndef COMMAND_PARSER_HPP
#define COMMAND_PARSER_HPP

#include <nlohmann/json.hpp>

#include <string>

#include "Enums/actionType.hpp"
#include "Models/shape.hpp"
#include "Models/shapeParams.hpp"

// One instruction from a client, e.g. "add a circle at (1, 1, 0) with diameter 4".
struct Command {
    ActionType action;
    ObjectType object;
    ActionArgs args;
};

Command ParseCommand(const nlohmann::ordered_json& json);

nlohmann::ordered_json CommandToJson(const Command& command);

std::string DescribeCommand(const Command& command);

#endif // COMMAND_PARSER_HPP
