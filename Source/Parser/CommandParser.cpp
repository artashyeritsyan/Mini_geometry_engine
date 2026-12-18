#include "Parser/CommandParser.hpp"

#include <cmath>
#include <climits>
#include <cstdlib>
#include <sstream>

#include "Exception/exception.hpp"
#include "Part.hpp"

using json = nlohmann::ordered_json;

namespace {

const int ACTION_COUNT    = static_cast<int>(ActionType::Activate) + 1;
const int OBJECT_COUNT    = static_cast<int>(ObjectType::Circle) + 1;
const int DIRECTION_COUNT = static_cast<int>(Direction::Bottom) + 1;

const char* const ACTION_NAMES[]    = {"Add", "Update", "Remove", "Deactivate Plane", "Activate Plane"};
const char* const OBJECT_NAMES[]    = {"Plane", "Point", "Line", "Circle"};
const char* const DIRECTION_NAMES[] = {"Front", "Back", "Right", "Left", "Top", "Bottom"};

const std::size_t FIELD_COUNTS[]      = {5, 3, 4, 4};
const std::size_t ID_FIELD_COUNT     = 2;

void CheckLength(const json& values, std::size_t expected) {
    if (values.size() != expected) {
        throw EngineException(ErrorCode::InvalidCommand, "expected " + std::to_string(expected) + " values, got " + std::to_string(values.size()));
    }
}

// Accepts a JSON number (4) or a number written as a string ("4").
double ToNumber(const json& value, const std::string& name) {
    if (value.is_number()) {
        return value.get<double>();
    }

    if (value.is_string()) {
        const std::string& str = value.get_ref<const std::string&>();
        char* end = nullptr;
        const double number = std::strtod(str.c_str(), &end);
        if (!str.empty() && end == str.c_str() + str.size() && std::isfinite(number)) {
            return number;
        }
    }
    throw EngineException(ErrorCode::InvalidCommand, "\"" + name + "\" must be a number");
}

double ReadPositive(const json& value, const std::string& key) {
    const double number = ToNumber(value, key);
    if (number <= 0) {
        throw EngineException(ErrorCode::InvalidCommand, "\"" + key + "\" must be greater than 0");
    }
    return number;
}

int ReadIndex(const json& value, const std::string& key, int count) {
    const double number = ToNumber(value, key);
    if (number != std::floor(number) || number < 0 || number >= count) {
        throw EngineException(ErrorCode::InvalidCommand, "\"" + key + "\" must be a whole number from 0 to " + std::to_string(count - 1));
    }
    return static_cast<int>(number);
}

unsigned int ReadId(const json& value) {
    const double number = ToNumber(value, "id");
    if (number != std::floor(number) || number < 1 || number > UINT_MAX) {
        throw EngineException(ErrorCode::InvalidCommand, "\"id\" must be a whole number greater than 0");
    }
    return static_cast<unsigned int>(number);
}

Vector3D ReadVector(const json& value, const std::string& key) {
    if (value.is_array() && value.size() == 3) {
        return Vector3D(ToNumber(value[0], key + "[0]"),
                        ToNumber(value[1], key + "[1]"),
                        ToNumber(value[2], key + "[2]"));
    }
    throw EngineException(ErrorCode::InvalidCommand, "\"" + key + "\" must be [x, y, z]");
}

std::ostream& operator<<(std::ostream& out, const Vector3D& vector) {
    return out << "(" << vector.x << ", " << vector.y << ", " << vector.z << ")";
}

} // namespace

Command ParseCommand(const json& values, Part& part)
{
    if (!values.is_array() || values.empty()) {
        throw EngineException(ErrorCode::InvalidCommand, "expected a non-empty command array");
    }

    Command command{};
    command.action = static_cast<ActionType>(ReadIndex(values[0], "action", ACTION_COUNT));

    if (command.action == ActionType::Deactivate) {
        CheckLength(values, 1);
        return command;
    }

    if (command.action == ActionType::Remove || command.action == ActionType::Activate) {
        CheckLength(values, ID_FIELD_COUNT);
        command.id = ReadId(values[1]);
        return command;
    }

    if (values.size() < 2) {
        throw EngineException(ErrorCode::InvalidCommand, "expected a type or id");
    }

    if (command.action == ActionType::Update) {
        command.id = ReadId(values[1]);

        if (values.size() != 3 && values.size() != 4) {
            throw EngineException(ErrorCode::InvalidCommand, "expected [1, id, position] or [1, id, position, end/diameter]");
        }

        command.args.position = ReadVector(values[2], "position");
        command.object = part.GetType(command.id);

        switch (command.object) {
        case ObjectType::Plane:
            break;

        case ObjectType::Point:
            CheckLength(values, 3);
            command.args.params = PointParams{};
            break;

        case ObjectType::Line:
            CheckLength(values, 4);
            command.args.params = LineParams{ReadVector(values[3], "end")};
            break;

        case ObjectType::Circle:
            CheckLength(values, 4);
            command.args.params = CircleParams{ReadPositive(values[3], "diameter")};
            break;
        }

        return command;
    }

    command.object = static_cast<ObjectType>(ReadIndex(values[1], "type", OBJECT_COUNT));

    CheckLength(values, FIELD_COUNTS[static_cast<int>(command.object)]);
    command.args.position = ReadVector(values[2], "position");

    switch (command.object) {
    case ObjectType::Plane:
        command.args.params = PlaneParams{
            ReadPositive(values[3], "size"),
            static_cast<Direction>(ReadIndex(values[4], "direction", DIRECTION_COUNT))};
        break;
    case ObjectType::Point:
        command.args.params = PointParams{};
        break;
    case ObjectType::Line:
        command.args.params = LineParams{ReadVector(values[3], "end")};
        break;
    case ObjectType::Circle:
        command.args.params = CircleParams{ReadPositive(values[3], "diameter")};
        break;
    }

    return command;
}

std::string DescribeCommand(const Command& command)
{
    std::ostringstream text;
    text << ACTION_NAMES[static_cast<int>(command.action)] << " ";

    if (command.action != ActionType::Add) {
        text << command.id;

        if (command.action == ActionType::Update) {
            text << " at " << command.args.position;

            if (std::holds_alternative<LineParams>(command.args.params)) {
                text << " to " << std::get<LineParams>(command.args.params).end;
            }
            else if (std::holds_alternative<CircleParams>(command.args.params)) {
                text << ", diameter " << std::get<CircleParams>(command.args.params).diameter;
            }
        }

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
