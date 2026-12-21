#include <gtest/gtest.h>
#include <limits>

#include "Exception/exception.hpp"
#include "Models/point.hpp"

TEST(PointTest, ConstructorCheck) {
    Point point(7, Vector3D(3, 4, 5));

    EXPECT_EQ(point.GetId(), 7);
    EXPECT_EQ(point.GetType(), ObjectType::Point);
    EXPECT_NEAR(point.GetPosition().x, 3, EPSILON);
    EXPECT_NEAR(point.GetPosition().y, 4, EPSILON);
    EXPECT_NEAR(point.GetPosition().z, 5, EPSILON);
}

TEST(PointTest, SetPositionCheck) {
    Point point(1, Vector3D(1, 2, 3));

    point.SetPosition(Vector3D(4, 5, 6));

    EXPECT_NEAR(point.GetPosition().x, 4, EPSILON);
    EXPECT_NEAR(point.GetPosition().y, 5, EPSILON);
    EXPECT_NEAR(point.GetPosition().z, 6, EPSILON);
    EXPECT_EQ(point.GetId(), 1u);
}

TEST(PointTest, MoveToZeroCheck) {
    Point point(1, Vector3D(3, 4, 5));

    point.SetPosition(Vector3D(0, 0, 0));

    EXPECT_NEAR(point.GetPosition().x, 0, EPSILON);
    EXPECT_NEAR(point.GetPosition().y, 0, EPSILON);
    EXPECT_NEAR(point.GetPosition().z, 0, EPSILON);
}

TEST(PointTest, DistanceCheck) {
    Point a(1, Vector3D(1, 2, 0));
    Point b(2, Vector3D(4, 6, 0));

    EXPECT_NEAR(a.DistanceTo(b), 5, EPSILON);
}

TEST(PointTest, DistanceWithZCheck) {
    Point a(1, Vector3D(0, 0, 0));
    Point b(2, Vector3D(1, 2, 2));

    EXPECT_NEAR(a.DistanceTo(b), 3, EPSILON);
}

TEST(PointTest, DistanceCorrectnessCheck) {
    Point a(1, Vector3D(-3, 2, 5));
    Point b(2, Vector3D(4, -1, 2));

    EXPECT_NEAR(a.DistanceTo(b), b.DistanceTo(a), EPSILON);
}

TEST(PointTest, DistanceToItselfCheck) {
    Point point(1, Vector3D(3, -4, 5));

    EXPECT_NEAR(point.DistanceTo(point), 0, EPSILON);
}


TEST(PointTest, NegativePositionOkCheck) {
    Point point(1, Vector3D(-1, -2, -3));

    EXPECT_NEAR(point.GetPosition().x, -1, EPSILON);
    EXPECT_NEAR(point.GetPosition().y, -2, EPSILON);
    EXPECT_NEAR(point.GetPosition().z, -3, EPSILON);
}

TEST(PointTest, LargePositionCheck) {
    Point point(1, Vector3D(20000, -30000, 40000));

    EXPECT_NEAR(point.GetPosition().x, 20000, EPSILON);
    EXPECT_NEAR(point.GetPosition().y, -30000, EPSILON);
    EXPECT_NEAR(point.GetPosition().z, 40000, EPSILON);
}

TEST(PointTest, InvalidPositionExceptionCheck) {
    Point point(1, Vector3D(1, 2, 3));
    double nan = std::numeric_limits<double>::quiet_NaN();

    EXPECT_THROW(point.SetPosition(Vector3D(4, 5, nan)), EngineException);

    EXPECT_NEAR(point.GetPosition().x, 1, EPSILON);
    EXPECT_NEAR(point.GetPosition().y, 2, EPSILON);
    EXPECT_NEAR(point.GetPosition().z, 3, EPSILON);
}
