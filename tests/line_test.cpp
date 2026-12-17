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
    line.SetStartPos(Vector3D(0, 1, 2));
    line.SetEndPos(Vector3D(3, 0, 4));
    EXPECT_EQ(line.GetStartPos().z, 0);
    EXPECT_EQ(line.GetEndPos().z, 0);

    line.SetStartPos(Vector3D(5, 6, 0));
    line.SetEndPos(Vector3D(7, 8, 0));
    EXPECT_EQ(line.GetStartPos().x, 5);
    EXPECT_EQ(line.GetEndPos().x, 7);
}
