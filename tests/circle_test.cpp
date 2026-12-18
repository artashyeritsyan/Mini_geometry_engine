#include <gtest/gtest.h>


#include "Exception/exception.hpp"
#include "Models/circle.hpp"
#include "Actions/AllActions.hpp"
#include "Parser/CommandParser.hpp"


TEST(CircleTest, CorrectDiameter) {
    EXPECT_NEAR(Circle(1, Vector3D(0, 0, 0), 10).GetDiameter(), 10, EPSILON);

}

TEST(CircleTest, CenterCheck) {
    Circle circle(1, Vector3D(0, 0, 0), 10);
    EXPECT_NEAR(circle.GetPosition().x, 0, EPSILON);
    EXPECT_NEAR(circle.GetPosition().y, 0, EPSILON);
    EXPECT_NEAR(circle.GetPosition().z, 0, EPSILON);
}

TEST(CircleTest, DiameterCheck) {
    Circle circle(1, Vector3D(0, 0, 0), 10);
    EXPECT_NEAR(circle.GetDiameter(), 10, EPSILON);

    circle.SetDiameter(20);
    EXPECT_NEAR(circle.GetDiameter(), 20, EPSILON);

    EXPECT_THROW(circle.SetDiameter(0), EngineException);

    EXPECT_THROW(circle.SetDiameter(-5), EngineException);
    circle.SetDiameter(EPSILON);
    EXPECT_THROW(circle.SetDiameter(EPSILON / 2), EngineException);
    EXPECT_DOUBLE_EQ(circle.GetDiameter(), EPSILON);
    EXPECT_THROW(Circle(1, {0, 0, 0}, 1e-300), EngineException);
}

TEST(CircleTest, CommandsCheckCenterAndRadiusBeforeCreatingOrUpdating) {
    Part part;
    auto execute = [&](const nlohmann::ordered_json& values) {
        return CreateAction(part, ParseCommand(values))->Execute();
    };

    EXPECT_THROW(execute({0, 3, {0, 0, 5}, 2}), EngineException);
    execute({0, 0, {0, 0, 5}, 10, 0});
    EXPECT_THROW(execute({0, 3, {0, 0, 5}}), EngineException);
    EXPECT_THROW(execute({0, 3, {0, 0, 5}, 0}), EngineException);
    EXPECT_THROW(execute({0, 3, {0, 0, 6}, 2}), EngineException);
    EXPECT_THROW(execute({0, 3, {4, 0, 5}, 4}), EngineException);

    const auto id = execute({0, 3, {0, 0, 5}, 2});
    const auto* original = &part.GetObject(id);
    EXPECT_EQ(execute({1, 3, id, {3, -3, 5}, 4}), id);
    ASSERT_EQ(&part.GetObject(id), original);
    const auto& circle = dynamic_cast<const Circle&>(*original);
    auto checkGeometry = [&] {
        EXPECT_DOUBLE_EQ(circle.GetPosition().x, 3);
        EXPECT_DOUBLE_EQ(circle.GetPosition().y, -3);
        EXPECT_DOUBLE_EQ(circle.GetPosition().z, 5);
        EXPECT_DOUBLE_EQ(circle.GetDiameter(), 4);
    };
    checkGeometry();
    EXPECT_THROW(execute({1, 3, id, {0, 4, 5}, 6}), EngineException);
    checkGeometry();
    EXPECT_THROW(execute({1, 3, id, {0, 0, 6}, 2}), EngineException);
    checkGeometry();
    EXPECT_THROW(part.UpdateCircle(id, {1, 1, 5}, -2), EngineException);
    checkGeometry();
}
