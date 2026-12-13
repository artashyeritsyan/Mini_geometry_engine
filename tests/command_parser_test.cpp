#include <gtest/gtest.h>

#include "Exception/exception.hpp"
#include "Parser/CommandParser.hpp"

using json = nlohmann::ordered_json;

TEST(CommandParserTest, ParsesAddCircle) {
    const Command command = ParseCommand(json::parse(
        R"({"action": 0, "type": 3, "position": [1, 2, 0], "diameter": 4})"));

    EXPECT_EQ(command.action, ActionType::Add);
    EXPECT_EQ(command.object, ObjectType::Circle);
    EXPECT_DOUBLE_EQ(command.args.position.y, 2);
    EXPECT_DOUBLE_EQ(std::get<CircleParams>(command.args.params).diameter, 4);
}

TEST(CommandParserTest, ParsesPlaneWithStringsAndObjectPosition) {
    const Command command = ParseCommand(json::parse(
        R"({"action": "1", "type": "0", "position": {"x": 1, "y": 0, "z": 3},
            "size": "50", "direction": 4})"));

    EXPECT_EQ(command.action, ActionType::Update);
    EXPECT_EQ(command.object, ObjectType::Plane);
    EXPECT_DOUBLE_EQ(command.args.position.z, 3);
    EXPECT_DOUBLE_EQ(std::get<PlaneParams>(command.args.params).size, 50);
    EXPECT_EQ(std::get<PlaneParams>(command.args.params).direction, Direction::Top);
}

TEST(CommandParserTest, ParsesAddPoint) {
    const Command command = ParseCommand(json::parse(
        R"({"action": 0, "type": 1, "position": [4, 5, 0]})"));

    EXPECT_EQ(command.object, ObjectType::Point);
    EXPECT_DOUBLE_EQ(command.args.position.x, 4);
    EXPECT_DOUBLE_EQ(command.args.position.y, 5);
    EXPECT_TRUE(std::holds_alternative<PointParams>(command.args.params));
}

TEST(CommandParserTest, ParsesAddLine) {
    const Command command = ParseCommand(json::parse(
        R"({"action": 0, "type": 2, "position": [0, 0, 0], "end": [3, 4, 0]})"));

    EXPECT_EQ(command.object, ObjectType::Line);
    const Vector3D& end = std::get<LineParams>(command.args.params).end;
    EXPECT_DOUBLE_EQ(end.x, 3);
    EXPECT_DOUBLE_EQ(end.y, 4);
    EXPECT_DOUBLE_EQ(end.z, 0);
}

TEST(CommandParserTest, RemoveNeedsNoPosition) {
    const Command command = ParseCommand(json::parse(R"({"action": 2, "type": 1})"));
    EXPECT_EQ(command.action, ActionType::Remove);
    EXPECT_EQ(command.object, ObjectType::Point);
}

TEST(CommandParserTest, RejectsInvalidCommands) {
    const char* invalid[] = {
        R"([1, 2, 3])",                                                  // not an object
        R"({"type": 1, "position": [0, 0, 0]})",                         // no action
        R"({"action": 3, "type": 1, "position": [0, 0, 0]})",            // action out of range
        R"({"action": 0, "type": 4, "position": [0, 0, 0]})",            // type out of range
        R"({"action": 0.5, "type": 1, "position": [0, 0, 0]})",          // not a whole number
        R"({"action": 0, "type": 1})",                                   // no position
        R"({"action": 0, "type": 1, "position": [0, 0]})",               // 2 coordinates
        R"({"action": 0, "type": 1, "position": [0, "a", 0]})",          // not a number
        R"({"action": 0, "type": 2, "position": [0, 0, 0]})",            // line without end
        R"({"action": 0, "type": 3, "position": [0, 0, 0], "diameter": 0})",
        R"({"action": 0, "type": 0, "position": [0, 0, 0], "size": 1, "direction": 6})",
        R"({"action": 0, "type": 1, "position": [0, 0, 0], "diameter": 4})",  // point with extra field
        R"({"action": 0, "type": 3, "position": [0, 0, 0], "diameter": 4, "end": [1, 1, 0]})",
        R"({"action": 0, "type": 0, "position": [0, 0, 0], "size": 1, "direction": 0, "x": 1})",
        R"({"action": 2, "type": 1, "position": [0, 0, 0]})",                // remove with extra field
    };
    for (const char* text : invalid) {
        EXPECT_THROW(ParseCommand(json::parse(text)), EngineException) << text;
    }
}
