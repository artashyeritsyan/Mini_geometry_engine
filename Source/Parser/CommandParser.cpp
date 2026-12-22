#include "Parser/CommandParser.hpp"

#include <climits>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string_view>
#include <variant>

#include "Exception/exception.hpp"

using json = nlohmann::ordered_json;

namespace {

const int ACTION_COUNT    = static_cast<int>(ActionType::Activate) + 1;
const int OBJECT_COUNT    = static_cast<int>(ObjectType::Circle) + 1;
const int DIRECTION_COUNT = static_cast<int>(Direction::Bottom) + 1;

const char* const ACTION_NAMES[]    = {"add", "update", "remove", "deactivate", "activate"};
const char* const OBJECT_NAMES[]    = {"plane", "point", "line", "circle"};
const char* const DIRECTION_NAMES[] = {"front", "back", "right", "left", "top", "bottom"};

const std::size_t FIELD_COUNTS[]      = {5, 3, 4, 4};
const std::size_t ID_FIELD_COUNT     = 2;


std::string_view NextNumber(std::string_view text, std::size_t& pos)
{
    while (pos < text.size()) {
        const char c = text[pos++];
        if (c == '"') {
            while (pos < text.size()) {
                const char ch = text[pos++];
                if (ch == '"') break;
                if (ch == '\\' && pos < text.size()) ++pos;
            }
        }
        else if (c == '-' || (c >= '0' && c <= '9')) {
            const std::size_t start = pos - 1;
            pos = text.find_first_not_of("0123456789.eE+-", pos);
            return text.substr(start, pos - start);
        }
    }
    return {};
}

std::string_view SignificantDigits(std::string_view token)
{
    const auto mantissa = token.substr(0, token.find_first_of("eE"));
    const auto first = mantissa.find_first_of("123456789");
    if (first == mantissa.npos) return {};
    return mantissa.substr(first);
}

void CheckLength(const json& values, std::size_t expected) {
    if (values.size() != expected) {
        throw EngineException(ErrorCode::InvalidCommand, "expected " + std::to_string(expected) + " values, got " + std::to_string(values.size()));
    }
}

double ToNumber(const json& value, const std::string& parameterName) {
    if (value.is_number()) {
        const double number = value.get<double>();
        if (std::isfinite(number)) return number;
    }

    throw EngineException(ErrorCode::InvalidCommand, "\"" + parameterName + "\" must be a number");
}


unsigned int ReadInteger(const json& value, const std::string& name,
                         unsigned int minimum, unsigned int maximum)
{
    if (value.is_number_integer() && value >= minimum && value <= maximum) {
        return value.get<unsigned int>();
    }
    
    throw EngineException(ErrorCode::InvalidCommand,
        "\"" + name + "\" must be an integer from " + std::to_string(minimum) +
        " to " + std::to_string(maximum));
}

int ReadIndex(const json& value, const std::string& name, int count) {
    return static_cast<int>(ReadInteger(value, name, 0, count - 1));
}

unsigned int ReadId(const json& value) {
    return ReadInteger(value, "id", 1, UINT_MAX);
}


Vector3D ReadVector(const json& value, const std::string& parameterName) {
    if (value.is_array() && value.size() == 3) {
        return Vector3D(ToNumber(value[0], parameterName + "[0]"),
                        ToNumber(value[1], parameterName + "[1]"),
                        ToNumber(value[2], parameterName + "[2]"));
    }
    throw EngineException(ErrorCode::InvalidCommand, "\"" + parameterName + "\" must be [x, y, z]");
}

json VectorJson(const Vector3D& vector) {
    return {vector.x, vector.y, vector.z};
}

} // namespace

json ParseMessage(const std::string& text)
{
    if (text.find('\0') != std::string::npos) {
        throw std::runtime_error("unexpected NUL byte");
    }

    std::size_t pos = 0;
    bool commands = false;
    return json::parse(text, [&](int depth, json::parse_event_t event, json& value) {
        if (depth > 32) throw std::runtime_error("too deeply nested");
        if (depth == 0) commands = event == json::parse_event_t::array_start;
        if (!commands || event != json::parse_event_t::value || !value.is_number()) return true;

        const auto token = NextNumber(text, pos);
        if (!value.is_number_float()) return true;

        // Reject nonzero decimals that underflowed, without dropping the rest of a batch.
        const double number = value.get<double>();
        if (number == 0 && !SignificantDigits(token).empty()) {
            value = nullptr;
        }
        return true;
    });
}

Command ParseCommand(const json& values)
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

    if (command.action == ActionType::Remove) {
        CheckLength(values, ID_FIELD_COUNT);
        const auto& ids = values[1];
        if (ids.is_array()) {
            if (ids.empty()) {
                throw EngineException(ErrorCode::InvalidCommand, "Remove requires at least one ID");
            }
            command.ids.reserve(ids.size());
            for (const auto& id : ids) {
                command.ids.push_back(ReadId(id));
            }
        }
        else {
            command.ids.push_back(ReadId(ids));
        }
        if (command.ids.size() == 1) command.id = command.ids.front();
        return command;
    }

    if (command.action == ActionType::Activate) {
        CheckLength(values, ID_FIELD_COUNT);
        command.id = ReadId(values[1]);
        return command;
    }

    if (values.size() < 2) {
        throw EngineException(ErrorCode::InvalidCommand, "expected a type or id");
    }

    const int type = ReadIndex(values[1], "type", OBJECT_COUNT);
    command.object = static_cast<ObjectType>(type);

    std::size_t positionIndex = 2;
    if (command.action == ActionType::Update) {
        CheckLength(values, FIELD_COUNTS[type] + 1);
        command.id = ReadId(values[2]);
        positionIndex = 3;
    }
    else {
        CheckLength(values, FIELD_COUNTS[type]);
    }

    command.position = ReadVector(values[positionIndex], "position");

    switch (command.object) {
    case ObjectType::Plane:
        command.params = PlaneParams{
            ToNumber(values[positionIndex + 1], "size"),
            static_cast<Direction>(ReadIndex(values[positionIndex + 2], "direction", DIRECTION_COUNT))};
        break;
    case ObjectType::Point:
        break;
    case ObjectType::Line:
        command.params = LineParams{ReadVector(values[positionIndex + 1], "end")};
        break;
    case ObjectType::Circle:
        command.params = CircleParams{ToNumber(values[positionIndex + 1], "radius")};
        break;
    }

    return command;
}

json DescribeCommand(const Command& command)
{
    if (command.action == ActionType::Remove && command.ids.size() > 1) {
        return {{"status", "ok"}, {"action", "remove"}, {"ids", command.ids}};
    }

    json response = {
        {"status", "ok"},
        {"id", command.id},
        {"action", ACTION_NAMES[static_cast<int>(command.action)]}
    };

    if (command.action != ActionType::Add && command.action != ActionType::Update) {
        return response;
    }

    response["type"] = OBJECT_NAMES[static_cast<int>(command.object)];
    response["position"] = VectorJson(command.position);

    switch (command.object) {
    case ObjectType::Plane: {
        const auto& plane = std::get<PlaneParams>(command.params);
        response["size"] = plane.size;
        response["direction"] = DIRECTION_NAMES[static_cast<int>(plane.direction)];
        break;
    }
    case ObjectType::Line:
        response["end"] = VectorJson(std::get<LineParams>(command.params).end);
        break;
    case ObjectType::Circle:
        response["radius"] = std::get<CircleParams>(command.params).radius;
        break;
    case ObjectType::Point:
        break;
    }

    return response;
}
