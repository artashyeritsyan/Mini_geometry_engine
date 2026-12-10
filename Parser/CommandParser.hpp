#ifndef COMMAND_PARSER_HPP
#define COMMAND_PARSER_HPP

#include <nlohmann/json.hpp>

#include <string>

#include "../Enums/actionType.hpp"
#include "../Models/shape.hpp"
#include "../Models/shapeParams.hpp"

// One instruction from a client, e.g. "add a circle at (1, 1, 0) with diameter 4".
struct Command {
    ActionType action;
    ObjectType object;
    ActionArgs args;
};

// Reads a command from JSON such as:
//   {"action": 0, "type": 3, "position": [1, 1, 0], "diameter": 4}
// Throws EngineException with a readable reason if a field is missing or invalid.
Command ParseCommand(const nlohmann::ordered_json& json);

// Turns a command back into JSON, to show the client what the server understood.
nlohmann::ordered_json CommandToJson(const Command& command);

// Describes a command in words, e.g. "Add Circle at (1, 1, 0), diameter 4".
std::string DescribeCommand(const Command& command);

#endif // COMMAND_PARSER_HPP
