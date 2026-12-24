#include <gtest/gtest.h>
#include <limits>


#include "Exception/exception.hpp"
#include "Models/circle.hpp"
#include "Part.hpp"


TEST(CircleTest, CorrectRadius) {
    EXPECT_NEAR(Circle(1, Vector3D(0, 0, 0), 10).GetRadius(), 10, EPSILON);
}

TEST(CircleTest, CenterCheck) {
    Circle circle(1, Vector3D(0, 0, 0), 10);
    EXPECT_NEAR(circle.GetPosition().x, 0, EPSILON);
    EXPECT_NEAR(circle.GetPosition().y, 0, EPSILON);
    EXPECT_NEAR(circle.GetPosition().z, 0, EPSILON);
}

TEST(CircleTest, PositionChangeCheck) {
    Circle circle(1, Vector3D(0, 0, 0), 10);

    circle.SetPosition(Vector3D(3, 4, 5));

    EXPECT_NEAR(circle.GetRadius(), 10, EPSILON);
    EXPECT_NEAR(circle.GetPosition().x, 3, EPSILON);
    EXPECT_NEAR(circle.GetPosition().y, 4, EPSILON);
    EXPECT_NEAR(circle.GetPosition().z, 5, EPSILON);
}

TEST(CircleTest, RadiusChangeCheck) {
    Circle circle(1, Vector3D(1, 2, 3), 10);

    circle.SetRadius(20);

    EXPECT_NEAR(circle.GetRadius(), 20, EPSILON);
    EXPECT_NEAR(circle.GetPosition().x, 1, EPSILON);
    EXPECT_NEAR(circle.GetPosition().y, 2, EPSILON);
    EXPECT_NEAR(circle.GetPosition().z, 3, EPSILON);
}

TEST(CircleTest, MoveToZeroCheck) {
    Circle circle(1, Vector3D(1, -2, 3), 10);

    circle.SetPosition(Vector3D(0, 0, 0));

    EXPECT_NEAR(circle.GetPosition().x, 0, EPSILON);
    EXPECT_NEAR(circle.GetPosition().y, 0, EPSILON);
    EXPECT_NEAR(circle.GetPosition().z, 0, EPSILON);
}

TEST(CircleTest, PositionChangeKeepsId) {
    Circle circle(7, Vector3D(1, 2, 3), 10);

    circle.SetPosition(Vector3D(-3, -4, -5));

    EXPECT_EQ(circle.GetId(), 7);
    EXPECT_EQ(circle.GetType(), ObjectType::Circle);
}

TEST(CircleTest, InvalidRadiusExceptionCHeck) {
    Circle circle(1, Vector3D(0, 0, 0), 10);

    EXPECT_THROW(circle.SetRadius(-5), EngineException);
    EXPECT_NEAR(circle.GetRadius(), 10, EPSILON);
}

TEST(CircleTest, RejectInvalidCenter) {
    double infinity = std::numeric_limits<double>::infinity();

    EXPECT_THROW(Circle(1, Vector3D(0, -infinity, 0), 10), EngineException);
}

TEST(CircleTest, InvalidPositionExceptionCheck) {
    Circle circle(1, Vector3D(1, 2, 3), 10);
    double nan = std::numeric_limits<double>::quiet_NaN();

    EXPECT_THROW(circle.SetPosition(Vector3D(4, 5, nan)), EngineException);

    EXPECT_NEAR(circle.GetPosition().x, 1, EPSILON);
    EXPECT_NEAR(circle.GetPosition().y, 2, EPSILON);
    EXPECT_NEAR(circle.GetPosition().z, 3, EPSILON);
}

TEST(CircleTest, RadiusFullCheck) {
    Circle circle(1, Vector3D(0, 0, 0), 10);
    EXPECT_NEAR(circle.GetRadius(), 10, EPSILON);

    circle.SetRadius(20);
    EXPECT_NEAR(circle.GetRadius(), 20, EPSILON);

    EXPECT_THROW(circle.SetRadius(0), EngineException);

    EXPECT_THROW(circle.SetRadius(-5), EngineException);
    circle.SetRadius(EPSILON);
    EXPECT_THROW(circle.SetRadius(EPSILON / 2), EngineException);
    EXPECT_DOUBLE_EQ(circle.GetRadius(), EPSILON);
    EXPECT_THROW(Circle(1, {0, 0, 0}, 1e-300), EngineException);
}

TEST(CircleTest, UpdateCircleChangesCenterAndRadius) {
    Part part;
    part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int id = part.CreateCircle(Vector3D(1, 2, 0), 3);

    EXPECT_EQ(part.UpdateCircle(id, Vector3D(4, 5, 0), 6), id);

    const Circle& circle = dynamic_cast<const Circle&>(part.GetObject(id));
    
    EXPECT_NEAR(circle.GetPosition().x, 4, EPSILON);
    EXPECT_NEAR(circle.GetPosition().y, 5, EPSILON);
    EXPECT_NEAR(circle.GetPosition().z, 0, EPSILON);
    EXPECT_NEAR(circle.GetRadius(), 6, EPSILON);
}

TEST(CircleTest, InvalidRadiusKeepsCenterAndRadius) {
    Part part;
    part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int id = part.CreateCircle(Vector3D(1, 2, 0), 3);

    EXPECT_THROW(part.UpdateCircle(id, Vector3D(4, 5, 0), 0), EngineException);

    const Circle& circle = dynamic_cast<const Circle&>(part.GetObject(id));
    EXPECT_NEAR(circle.GetPosition().x, 1, EPSILON);
    EXPECT_NEAR(circle.GetPosition().y, 2, EPSILON);
    EXPECT_NEAR(circle.GetPosition().z, 0, EPSILON);
    EXPECT_NEAR(circle.GetRadius(), 3, EPSILON);
}

TEST(CircleTest, OutOfBoundsUpdateKeepsCenterAndRadiusCheck) {
    Part part;
    part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 10);
    unsigned int id = part.CreateCircle(Vector3D(1, 1, 0), 2);

    EXPECT_THROW(part.UpdateCircle(id, Vector3D(3, 0, 0), 3), EngineException);

    const Circle& circle = dynamic_cast<const Circle&>(part.GetObject(id));
    EXPECT_NEAR(circle.GetPosition().x, 1, EPSILON);
    EXPECT_NEAR(circle.GetPosition().y, 1, EPSILON);
    EXPECT_NEAR(circle.GetPosition().z, 0, EPSILON);
    EXPECT_NEAR(circle.GetRadius(), 2, EPSILON);
}
