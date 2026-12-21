#include "Parser/CommandParser.hpp"

#include <charconv>
#include <climits>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <limits>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <system_error>
#include <variant>

#include "Exception/exception.hpp"
#include "Models/plane.hpp"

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

// The JSON callback supplies the rounded number. Keep a cursor on the
// original tokens so a command can still distinguish 1e-400 from zero.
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

// Accepts a JSON number (4) or a number written as a string ("4").
double ToNumber(const json& value, const std::string& parameterName) {
    if (value.is_number()) {
        const double number = value.get<double>();
        if (std::isfinite(number)) return number;
    }

    if (value.is_string()) {
        const std::string& str = value.get_ref<const std::string&>();
        const char* first = str.data();
        const char* last = first + str.size();
        // from_chars accepts a leading minus but requires us to handle a plus.
        if (str.size() > 1 && str.front() == '+' && str[1] != '-') {
            ++first;
        }
        double number;
        const auto result = std::from_chars(first, last, number, std::chars_format::general);
        if (result.ec == std::errc{} && result.ptr == last && std::isfinite(number)) {
            return number;
        }
    }
    throw EngineException(ErrorCode::InvalidCommand, "\"" + parameterName + "\" must be a number");
}

// IDs and enum indices must never pass through double. Rounding a fractional
// ID could otherwise select an existing object for update or removal.
unsigned int ReadInteger(const json& value, const std::string& name,
                         unsigned int minimum, unsigned int maximum)
{
    if (value.is_number_unsigned()) {
        const auto number = value.get<json::number_unsigned_t>();
        if (number >= minimum && number <= maximum) return static_cast<unsigned int>(number);
    }
    else if (value.is_number_integer()) {
        const auto number = value.get<json::number_integer_t>();
        if (number >= minimum && number <= maximum) return static_cast<unsigned int>(number);
    }
    else if (value.is_string()) {
        const auto& text = value.get_ref<const std::string&>();
        const char* end = text.data() + text.size();
        unsigned int number;
        const auto result = std::from_chars(text.data(), end, number);
        if (result.ec == std::errc{} && result.ptr == end && number >= minimum && number <= maximum) {
            return number;
        }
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

// Only a decimal that rounded to exactly 10000 needs an extra check.
// At this boundary 9.999...e3 is below it and 1.000...1e4 is above it.
double ReadPlaneSize(const json& value)
{
    const double number = ToNumber(value, "size");
    if (value.is_string() && number == MAX_PLANE_SIZE) {
        const auto digits = SignificantDigits(value.get_ref<const std::string&>());
        if (!digits.empty() && digits.front() == '1' && digits.find_first_of("123456789", 1) != digits.npos) {
            throw EngineException(ErrorCode::InvalidGeometry, "Plane size cannot be greater than " + std::to_string(MAX_PLANE_SIZE));
        }
    }
    return number;
}

Vector3D ReadVector(const json& value, const std::string& parameterName) {
    if (value.is_array() && value.size() == 3) {
        return Vector3D(ToNumber(value[0], parameterName + "[0]"),
                        ToNumber(value[1], parameterName + "[1]"),
                        ToNumber(value[2], parameterName + "[2]"));
    }
    throw EngineException(ErrorCode::InvalidCommand, "\"" + parameterName + "\" must be [x, y, z]");
}

std::ostream& operator<<(std::ostream& out, const Vector3D& vector) {
    return out << "(" << vector.x << ", " << vector.y << ", " << vector.z << ")";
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

        // Let the command parser check the original decimal before rounding
        // can hide underflow or a value just above the maximum.
        const double number = std::abs(value.get<double>());
        if ((number == 0 && !SignificantDigits(token).empty()) ||
            number == MAX_PLANE_SIZE) {
            value = std::string(token);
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

    if (command.action == ActionType::Remove || command.action == ActionType::Activate) {
        CheckLength(values, ID_FIELD_COUNT);
        command.id = ReadId(values[1]);
        return command;
    }

    if (values.size() < 2) {
        throw EngineException(ErrorCode::InvalidCommand, "expected a type or id");
    }

    command.object = static_cast<ObjectType>(ReadIndex(values[1], "type", OBJECT_COUNT));
    const bool isUpdate = command.action == ActionType::Update;
    const std::size_t positionIndex = isUpdate ? 3 : 2;
    CheckLength(values, FIELD_COUNTS[static_cast<int>(command.object)] + (isUpdate ? 1 : 0));

    if (isUpdate) {
        command.id = ReadId(values[2]);
    }
    command.position = ReadVector(values[positionIndex], "position");

    switch (command.object) {
    case ObjectType::Plane:
        command.params = PlaneParams{
            ReadPlaneSize(values[positionIndex + 1]),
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

std::string DescribeCommand(const Command& command)
{
    std::ostringstream text;
    text << std::setprecision(std::numeric_limits<double>::max_digits10);
    text << ACTION_NAMES[static_cast<int>(command.action)] << " ";

    if (command.action != ActionType::Add) {
        text << command.id;

        if (command.action == ActionType::Update) {
            text << " at " << command.position;

            if (std::holds_alternative<LineParams>(command.params)) {
                text << " to " << std::get<LineParams>(command.params).end;
            }
            else if (std::holds_alternative<CircleParams>(command.params)) {
                text << ", radius " << std::get<CircleParams>(command.params).radius;
            }
        }

        return text.str();
    }

    text << OBJECT_NAMES[static_cast<int>(command.object)];

    text << " at " << command.position;

    switch (command.object) {
    case ObjectType::Plane: {
        const auto& plane = std::get<PlaneParams>(command.params);
        text << ", size " << plane.size
             << ", direction " << DIRECTION_NAMES[static_cast<int>(plane.direction)];
        break;
    }
    case ObjectType::Line:
        text << " to " << std::get<LineParams>(command.params).end;
        break;
    case ObjectType::Circle:
        text << ", radius " << std::get<CircleParams>(command.params).radius;
        break;
    default:
        break;
    }

    return text.str();
}
