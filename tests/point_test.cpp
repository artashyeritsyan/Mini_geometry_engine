#include <gtest/gtest.h>
#include <limits>

#include "Exception/exception.hpp"
#include "Models/point.hpp"
#include "Part.hpp"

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
    EXPECT_EQ(point.GetId(), 1);
}

TEST(PointTest, MoveToZeroCheck) {
    Point point(1, Vector3D(3, 4, 5));

    point.SetPosition(Vector3D(0, 0, 0));

    EXPECT_NEAR(point.GetPosition().x, 0, EPSILON);
    EXPECT_NEAR(point.GetPosition().y, 0, EPSILON);
    EXPECT_NEAR(point.GetPosition().z, 0, EPSILON);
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

TEST(PointTest, UpdatePointChangesPositionTest) {
    Part part;

    part.CreatePlane(Vector3D(0, 0, 10), PlaneDirection::Front, 100);
    unsigned int id = part.CreatePoint(Vector3D(1, 2, 10));

    EXPECT_EQ(part.UpdatePoint(id, Vector3D(3, 4, 10)), id);

    const Point& point = dynamic_cast<const Point&>(part.GetObject(id));
    EXPECT_NEAR(point.GetPosition().x, 3, EPSILON);
    EXPECT_NEAR(point.GetPosition().y, 4, EPSILON);
    EXPECT_NEAR(point.GetPosition().z, 10, EPSILON);
}

TEST(PointTest, InvalidUpdateKeepsPositionTest) {
    Part part;
    
    part.CreatePlane(Vector3D(0, 0, 10), PlaneDirection::Front, 100);
    unsigned int id = part.CreatePoint(Vector3D(1, 2, 10));

    EXPECT_THROW(part.UpdatePoint(id, Vector3D(3, 4, 0)), EngineException);

    const Point& point = dynamic_cast<const Point&>(part.GetObject(id));
    EXPECT_NEAR(point.GetPosition().x, 1, EPSILON);
    EXPECT_NEAR(point.GetPosition().y, 2, EPSILON);
    EXPECT_NEAR(point.GetPosition().z, 10, EPSILON);
}
