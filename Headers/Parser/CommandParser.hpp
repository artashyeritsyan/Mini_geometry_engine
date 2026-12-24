#ifndef COMMAND_PARSER_HPP
#define COMMAND_PARSER_HPP

#include <nlohmann/json.hpp>

#include <string>
#include <vector>

#include "Actions/Action.hpp"
#include "Enums/actionType.hpp"
#include "Models/object.hpp"
#include "Models/vector.hpp"
#include "Models/shapeParams.hpp"

struct Command {
    ActionType action;
    ObjectType object;
    unsigned int id = 0;
    Vector3D position{0, 0, 0};
    ShapeParams params{};
    std::vector<unsigned int> ids;
    int extrudeDirection = 0;
    double height = 0;
};

nlohmann::ordered_json ParseMessage(const std::string& text);
Command ParseCommand(const nlohmann::ordered_json& json);

nlohmann::ordered_json DescribeCommand(const Command& command, const ActionResult& result);

#endif // COMMAND_PARSER_HPP
