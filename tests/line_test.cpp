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

