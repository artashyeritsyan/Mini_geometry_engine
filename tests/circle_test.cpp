#include <gtest/gtest.h>


#include "Exception/exception.hpp"
#include "Models/circle.hpp"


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
}


