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

const int ACTION_COUNT    = static_cast<int>(ActionType::Extrude) + 1;
const int OBJECT_COUNT    = static_cast<int>(ObjectType::Circle) + 1;
const int DIRECTION_COUNT = static_cast<int>(PlaneDirection::Bottom) + 1;

const char* const ACTION_NAMES[]    = {"add", "update", "remove", "deactivate", "activate", "extrude"};
const char* const OBJECT_NAMES[]    = {"plane", "point", "line", "circle"};
const char* const DIRECTION_NAMES[] = {"front", "back", "right", "left", "top", "bottom"};

const std::size_t FIELD_COUNTS[] = {5, 3, 4, 4};

// The JSON parser validates the syntax. Walk the source to recover each
// number's original spelling, skipping quoted strings and their escapes.
std::string_view NextNumber(std::string_view text, std::size_t& pos)
{
    while (pos < text.size()) {
        const char c = text[pos++];
        if (c == '"') {
            while (pos < text.size()) {
                const char ch = text[pos++];
                if (ch == '"') break;
                if (ch == '\\') ++pos;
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

bool Underflowed(const json& value, std::string_view token)
{
    return value.is_number_float() && value.get<double>() == 0 &&
           token.find_first_of("123456789") < token.find_first_of("eE");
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

json EdgeJson(const Edge& edge)
{
    json result;
    if (const auto* line = std::get_if<Edge::LineData>(&edge.GetGeometry())) {
        result["type"] = "line";
        result["geometry"] = {{"start", VectorJson(line->start)}, {"end", VectorJson(line->end)}};
    }
    else {
        const auto& circle = std::get<Edge::CircleData>(edge.GetGeometry());
        result["type"] = "circle";
        result["geometry"] = {{"center", VectorJson(circle.center)}, {"radius", circle.radius}};
    }

    result["vertices"] = json::array();
    for (const Vertex& vertex : edge.GetVertices()) {
        result["vertices"].push_back({{"position", VectorJson(vertex.GetPosition())}});
    }
    return result;
}

json TopologyJson(const Topology& topology)
{
    json faces = json::array();
    for (const Face& face : topology.GetFaces()) {
        json edges = json::array();
        for (const Edge& edge : face.GetEdges()) {
            edges.push_back(EdgeJson(edge));
        }
        const char* type = face.GetFaceType() == FaceType::Planar ? "planar" : "cylindric";
        faces.push_back({{"type", type}, {"edges", edges}});
    }
    return {{"faces", faces}};
}

} // namespace

json ParseMessage(const std::string& text)
{
    if (text.find('\0') != std::string::npos) {
        throw std::runtime_error("unexpected NUL byte");
    }

    std::size_t numberPosition = 0;
    bool commandArray = false;
    return json::parse(text, [&](int depth, json::parse_event_t event, json& value) {
        if (depth > 32) throw std::runtime_error("too deeply nested");
        if (depth == 0 && event == json::parse_event_t::array_start) commandArray = true;

        if (commandArray && event == json::parse_event_t::value && value.is_number()) {
            const auto token = NextNumber(text, numberPosition);
            // Keep the batch intact so the command parser can reject just this value.
            if (Underflowed(value, token)) value = nullptr;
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

    switch (command.action) {
    case ActionType::Deactivate:
        CheckLength(values, 1);
        return command;
    case ActionType::Activate:
        CheckLength(values, 2);
        command.id = ReadId(values[1]);
        return command;
    case ActionType::Remove:
    case ActionType::Extrude: {
        const bool extrude = command.action == ActionType::Extrude;
        CheckLength(values, extrude ? 4 : 2);
        const auto& ids = values[1];
        if (ids.is_array()) {
            if (extrude && ids.size() < 3) {
                throw EngineException(ErrorCode::InvalidCommand, "Polygon extrusion requires at least three IDs");
            }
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
            if (extrude) command.id = command.ids.front();
        }
        if (extrude) {
            command.extrudeDirection = ReadIndex(values[2], "direction", 2);
            command.height = ToNumber(values[3], "height");
        }
        return command;
    }
    case ActionType::Add:
    case ActionType::Update:
        break;
    }

    if (values.size() < 2) {
        throw EngineException(ErrorCode::InvalidCommand, "expected a type or id");
    }

    const int type = ReadIndex(values[1], "type", OBJECT_COUNT);
    command.object = static_cast<ObjectType>(type);

    const bool isUpdate = command.action == ActionType::Update;
    const std::size_t positionIndex = isUpdate ? 3 : 2;
    CheckLength(values, FIELD_COUNTS[type] + isUpdate);
    if (isUpdate) {
        command.id = ReadId(values[2]);
    }

    command.position = ReadVector(values[positionIndex], "position");

    switch (command.object) {
    case ObjectType::Plane:
        command.params = PlaneParams{
            ToNumber(values[positionIndex + 1], "size"),
            static_cast<PlaneDirection>(ReadIndex(values[positionIndex + 2], "direction", DIRECTION_COUNT))};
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

json DescribeCommand(const Command& command, const ActionResult& result)
{
    if (command.action == ActionType::Extrude) {
        json response = {{"status", "ok"}, {"action", "extrude"}};
        if (command.ids.size() == 1) response["id"] = command.ids.front();
        else response["ids"] = command.ids;
        response["direction"] = command.extrudeDirection;
        response["height"] = command.height;
        response["topology"] = TopologyJson(std::get<Topology>(result));
        return response;
    }

    if (command.action == ActionType::Remove && command.ids.size() > 1) {
        return {{"status", "ok"}, {"action", "remove"}, {"ids", command.ids}};
    }

    json response = {
        {"status", "ok"},
        {"id", std::get<unsigned int>(result)},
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
