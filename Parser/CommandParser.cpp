#include "CommandParser.hpp"

#include <cmath>
#include <cstdlib>
#include <sstream>
#include <string>

#include "../Exception/exception.hpp"

namespace json = boost::json;

namespace {

const int ACTION_COUNT    = static_cast<int>(ActionType::Remove) + 1;
const int OBJECT_COUNT    = static_cast<int>(ObjectType::Count);
const int DIRECTION_COUNT = static_cast<int>(Direction::Bottom) + 1;

const char* const ACTION_NAMES[]    = {"Add", "Update", "Remove"};
const char* const OBJECT_NAMES[]    = {"Plane", "Point", "Line", "Circle"};
const char* const DIRECTION_NAMES[] = {"Front", "Back", "Right", "Left", "Top", "Bottom"};

[[noreturn]] void Fail(const std::string& reason) {
    throw EngineException(reason.c_str());
}

const json::value& Require(const json::object& object, const std::string& key) {
    const json::value* value = object.if_contains(key);
    if (!value) Fail("missing \"" + key + "\"");
    return *value;
}

// Accepts a JSON number (4) or a number written as a string ("4").
double ToNumber(const json::value& value, const std::string& name) {
    if (value.is_number()) return value.to_number<double>();

    if (const json::string* text = value.if_string()) {
        const std::string str(text->c_str());
        char* end = nullptr;
        const double number = std::strtod(str.c_str(), &end);
        if (!str.empty() && *end == '\0' && std::isfinite(number)) return number;
    }
    Fail("\"" + name + "\" must be a number");
}

double ReadNumber(const json::object& object, const std::string& key) {
    return ToNumber(Require(object, key), key);
}

double ReadPositive(const json::object& object, const std::string& key) {
    const double number = ReadNumber(object, key);
    if (number <= 0) Fail("\"" + key + "\" must be greater than 0");
    return number;
}

// Reads an enum index, e.g. "action": 0 for Add.
int ReadIndex(const json::object& object, const std::string& key, int count) {
    const double number = ReadNumber(object, key);
    if (number != std::floor(number) || number < 0 || number >= count) {
        Fail("\"" + key + "\" must be a whole number from 0 to " + std::to_string(count - 1));
    }
    return static_cast<int>(number);
}

// Accepts [x, y, z] or {"x": ..., "y": ..., "z": ...}.
Vector3D ReadVector(const json::object& object, const std::string& key) {
    const json::value& value = Require(object, key);

    if (const json::array* array = value.if_array(); array && array->size() == 3) {
        return Vector3D(ToNumber((*array)[0], key + "[0]"),
                        ToNumber((*array)[1], key + "[1]"),
                        ToNumber((*array)[2], key + "[2]"));
    }
    if (const json::object* xyz = value.if_object()) {
        return Vector3D(ReadNumber(*xyz, "x"), ReadNumber(*xyz, "y"), ReadNumber(*xyz, "z"));
    }
    Fail("\"" + key + "\" must be [x, y, z]");
}

json::array ToJson(const Vector3D& vector) {
    return {vector.x, vector.y, vector.z};
}

std::ostream& operator<<(std::ostream& out, const Vector3D& vector) {
    return out << "(" << vector.x << ", " << vector.y << ", " << vector.z << ")";
}

} // namespace

Command ParseCommand(const json::value& json)
{
    const json::object* object = json.if_object();
    if (!object) Fail("a command must be a JSON object");

    Command command{};
    command.action = static_cast<ActionType>(ReadIndex(*object, "action", ACTION_COUNT));
    command.object = static_cast<ObjectType>(ReadIndex(*object, "type", OBJECT_COUNT));

    // TODO: decide what Remove needs (an id?). For now it only needs "action" and "type".
    if (command.action == ActionType::Remove) {
        return command;
    }

    command.args.position = ReadVector(*object, "position");

    switch (command.object) {
    case ObjectType::Plane:
        command.args.params = PlaneParams{
            ReadPositive(*object, "size"),
            static_cast<Direction>(ReadIndex(*object, "direction", DIRECTION_COUNT))};
        break;
    case ObjectType::Point:
        command.args.params = PointParams{};
        break;
    case ObjectType::Line:
        command.args.params = LineParams{ReadVector(*object, "end")};
        break;
    case ObjectType::Circle:
        command.args.params = CircleParams{ReadPositive(*object, "diameter")};
        break;
    case ObjectType::Count:
        break; // ReadIndex already rejected it
    }

    return command;
}

json::object CommandToJson(const Command& command)
{
    json::object result;
    result["action"] = ACTION_NAMES[static_cast<int>(command.action)];
    result["object"] = OBJECT_NAMES[static_cast<int>(command.object)];

    if (command.action == ActionType::Remove) {
        return result;
    }

    result["position"] = ToJson(command.args.position);

    switch (command.object) {
    case ObjectType::Plane: {
        const auto& plane = std::get<PlaneParams>(command.args.params);
        result["size"] = plane.size;
        result["direction"] = DIRECTION_NAMES[static_cast<int>(plane.direction)];
        break;
    }
    case ObjectType::Line:
        result["end"] = ToJson(std::get<LineParams>(command.args.params).end);
        break;
    case ObjectType::Circle:
        result["diameter"] = std::get<CircleParams>(command.args.params).diameter;
        break;
    default:
        break;
    }

    return result;
}

std::string DescribeCommand(const Command& command)
{
    std::ostringstream text;
    text << ACTION_NAMES[static_cast<int>(command.action)] << " "
         << OBJECT_NAMES[static_cast<int>(command.object)];

    if (command.action == ActionType::Remove) {
        return text.str();
    }

    text << " at " << command.args.position;

    switch (command.object) {
    case ObjectType::Plane: {
        const auto& plane = std::get<PlaneParams>(command.args.params);
        text << ", size " << plane.size
             << ", direction " << DIRECTION_NAMES[static_cast<int>(plane.direction)];
        break;
    }
    case ObjectType::Line:
        text << " to " << std::get<LineParams>(command.args.params).end;
        break;
    case ObjectType::Circle:
        text << ", diameter " << std::get<CircleParams>(command.args.params).diameter;
        break;
    default:
        break;
    }

    return text.str();
}
