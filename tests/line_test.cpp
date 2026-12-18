#include <gtest/gtest.h>


#include "Exception/exception.hpp"
#include "Models/line.hpp"

TEST(LineTest, LengthCheck) {
    Line line(1, Vector3D(0, 0, 0), Vector3D(3, 4, 0));
    EXPECT_NEAR(line.Length(), 5, EPSILON);
}

TEST(LineTest, DirectionCheck) {
    Line line(1, Vector3D(0, 0, 0), Vector3D(3, 4, 0));
    EXPECT_NEAR(line.Direction().x, 3, EPSILON);
    EXPECT_NEAR(line.Direction().y, 4, EPSILON);
    EXPECT_NEAR(line.Direction().z, 0, EPSILON);
}

TEST(LineTest, InvalidLineCheck) {
    EXPECT_THROW(Line(1, Vector3D(0, 0, 0), Vector3D(0, 0, 0)), EngineException);
}

TEST(LineTest, NegativeDirectionCheck) {
    Line line(1, Vector3D(0, 0, 0), Vector3D(-3, -4, 0));
    EXPECT_NEAR(line.Length(), 5, EPSILON);
    EXPECT_NEAR(line.Direction().x, -3, EPSILON);
    EXPECT_NEAR(line.Direction().y, -4, EPSILON);
    EXPECT_NEAR(line.Direction().z, 0, EPSILON);
}


TEST(LineTest, EndpointsMustShareACoordinatePlane) {
    EXPECT_NO_THROW(Line(1, Vector3D(0, 1, 2), Vector3D(0, 3, 4)));
    EXPECT_NO_THROW(Line(1, Vector3D(1, 0, 2), Vector3D(3, -EPSILON / 2, 4)));
    EXPECT_NO_THROW(Line(1, Vector3D(1, 2, 0), Vector3D(3, 4, 0)));
    EXPECT_THROW(Line(1, Vector3D(0, 1, 2), Vector3D(3, 4, 0)), EngineException);
    EXPECT_THROW(Line(1, Vector3D(1, 2, EPSILON), Vector3D(3, 4, 0)), EngineException);
}

TEST(LineTest, EndpointUpdatesMustStayOnASharedPlane) {
    Line line(1, Vector3D(1, 2, 0), Vector3D(3, 4, 0));
    EXPECT_THROW(line.SetPositions({0, 1, 2}, {3, 0, 4}), EngineException);
    EXPECT_NEAR(line.GetStartPos().z, 0, EPSILON);
    EXPECT_NEAR(line.GetEndPos().z, 0, EPSILON);

    line.SetPositions({5, 6, 0}, {7, 8, 0});
    EXPECT_NEAR(line.GetStartPos().x, 5, EPSILON);
    EXPECT_NEAR(line.GetEndPos().x, 7, EPSILON);
}

TEST(LineTest, RejectsLengthsBelowEpsilon) {
    Line line(1, {0, 0, 0}, {1, 0, 0});
    EXPECT_THROW(line.SetPositions({0, 0, 0}, {EPSILON / 2, 0, 0}), EngineException);
    EXPECT_NEAR(line.Length(), 1, EPSILON);
    EXPECT_NO_THROW(line.SetPositions({0, 0, 0}, {EPSILON, 0, 0}));
}
