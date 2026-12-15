#include "Parser/CommandParser.hpp"

#include <cmath>
#include <climits>
#include <cstdlib>
#include <sstream>

#include "Exception/exception.hpp"

using json = nlohmann::ordered_json;

namespace {

const int ACTION_COUNT    = static_cast<int>(ActionType::Remove) + 1;
const int OBJECT_COUNT    = static_cast<int>(ObjectType::Circle) + 1;
const int DIRECTION_COUNT = static_cast<int>(Direction::Bottom) + 1;

const char* const ACTION_NAMES[]    = {"Add", "Update", "Remove"};
const char* const OBJECT_NAMES[]    = {"Plane", "Point", "Line", "Circle"};
const char* const DIRECTION_NAMES[] = {"Front", "Back", "Right", "Left", "Top", "Bottom"};

const std::size_t MAX_FIELDS[]      = {5, 3, 4, 4};
const std::size_t MAX_ID_FIELDS     = 2;

[[noreturn]] void Fail(const std::string& reason) {
    throw EngineException(reason);
}

void CheckLength(const json& object, std::size_t maxFields) {
    if (object.size() > maxFields) {
        Fail("too many fields: expected at most " + std::to_string(maxFields)
             + ", got " + std::to_string(object.size()));
    }
}

const json& Require(const json& object, const std::string& key) {
    const auto it = object.find(key);
    if (it == object.end()) Fail("missing \"" + key + "\"");
    return *it;
}

// Accepts a JSON number (4) or a number written as a string ("4").
double ToNumber(const json& value, const std::string& name) {
    if (value.is_number()) return value.get<double>();

    if (value.is_string()) {
        const std::string& str = value.get_ref<const std::string&>();
        char* end = nullptr;
        const double number = std::strtod(str.c_str(), &end);
        if (!str.empty() && end == str.c_str() + str.size() && std::isfinite(number)) return number;
    }
    Fail("\"" + name + "\" must be a number");
}

double ReadNumber(const json& object, const std::string& key) {
    return ToNumber(Require(object, key), key);
}

double ReadPositive(const json& object, const std::string& key) {
    const double number = ReadNumber(object, key);
    if (number <= 0) Fail("\"" + key + "\" must be greater than 0");
    return number;
}

// Reads an enum index, e.g. "action": 0 for Add.
int ReadIndex(const json& object, const std::string& key, int count) {
    const double number = ReadNumber(object, key);
    if (number != std::floor(number) || number < 0 || number >= count) {
        Fail("\"" + key + "\" must be a whole number from 0 to " + std::to_string(count - 1));
    }
    return static_cast<int>(number);
}

unsigned int ReadId(const json& object) {
    const double number = ReadNumber(object, "id");
    if (number != std::floor(number) || number < 1 || number > UINT_MAX) {
        Fail("\"id\" must be a whole number greater than 0");
    }
    return static_cast<unsigned int>(number);
}

Vector3D ReadVector(const json& object, const std::string& key) {
    const json& value = Require(object, key);

    if (value.is_array() && value.size() == 3) {
        return Vector3D(ToNumber(value[0], key + "[0]"),
                        ToNumber(value[1], key + "[1]"),
                        ToNumber(value[2], key + "[2]"));
    }
    if (value.is_object()) {
        return Vector3D(ReadNumber(value, "x"), ReadNumber(value, "y"), ReadNumber(value, "z"));
    }
    Fail("\"" + key + "\" must be [x, y, z]");
}

std::ostream& operator<<(std::ostream& out, const Vector3D& vector) {
    return out << "(" << vector.x << ", " << vector.y << ", " << vector.z << ")";
}

} // namespace

Command ParseCommand(const json& object)
{
    if (!object.is_object()) Fail("a command must be a JSON object");

    Command command{};
    command.action = static_cast<ActionType>(ReadIndex(object, "action", ACTION_COUNT));

    if (command.action != ActionType::Add) {
        command.id = ReadId(object);
        CheckLength(object, MAX_ID_FIELDS);
        return command;
    }

    command.object = static_cast<ObjectType>(ReadIndex(object, "type", OBJECT_COUNT));

    command.args.position = ReadVector(object, "position");

    switch (command.object) {
    case ObjectType::Plane:
        command.args.params = PlaneParams{
            ReadPositive(object, "size"),
            static_cast<Direction>(ReadIndex(object, "direction", DIRECTION_COUNT))};
        break;
    case ObjectType::Point:
        command.args.params = PointParams{};
        break;
    case ObjectType::Line:
        command.args.params = LineParams{ReadVector(object, "end")};
        break;
    case ObjectType::Circle:
        command.args.params = CircleParams{ReadPositive(object, "diameter")};
        break;
    }

    CheckLength(object, MAX_FIELDS[static_cast<int>(command.object)]);

    return command;
}

std::string DescribeCommand(const Command& command)
{
    std::ostringstream text;
    text << ACTION_NAMES[static_cast<int>(command.action)] << " ";

    if (command.action != ActionType::Add) {
        text << command.id;
        return text.str();
    }

    text << OBJECT_NAMES[static_cast<int>(command.object)];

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
