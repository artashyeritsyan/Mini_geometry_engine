#include <gtest/gtest.h>

#include <iostream>

#include "Exception/exception.hpp"
#include "Models/vector.hpp"

void ExpectVectorNear(const Vector3D& actual, const Vector3D& expected) {
    EXPECT_NEAR(actual.x, expected.x, EPSILON);
    EXPECT_NEAR(actual.y, expected.y, EPSILON);
    EXPECT_NEAR(actual.z, expected.z, EPSILON);
}

TEST(Vector3DTest, LengthCheck) {
    EXPECT_NEAR(Vector3D(6, 8, 0).Length(), 10, EPSILON);
    EXPECT_NEAR(Vector3D(0, 8, 6).Length(), 10, EPSILON);

    EXPECT_NEAR(Vector3D(0, 5, 0).Length(), 5, EPSILON);
}

TEST(Vector3DTest, LenghtNegativeCheck) {
    EXPECT_NEAR(Vector3D(-4, -3, 0).Length(), 5, EPSILON);
    EXPECT_NEAR(Vector3D(0, -4, -3).Length(), 5, EPSILON);

    EXPECT_NEAR(Vector3D(0, -5, 0).Length(), 5, EPSILON);
}

TEST(Vector3DTest, LenghtZeroCheck) {
    EXPECT_NEAR(Vector3D(0, 0, 0).Length(), 0, EPSILON);
    // EXPECT_NEAR(Vector3D(0, -4, -3).Length(), , EPSILON);
}


TEST(Vector3DTest, NormalizeZero) {
    EXPECT_THROW(Vector3D(0, 0, 0).Normalized(), EngineException);
}

TEST(Vector3DTest, NormalizeCorrectness) {
    ExpectVectorNear(Vector3D(0, 4, 0).Normalized(), Vector3D(0, 1, 0));

    ExpectVectorNear(Vector3D(3, 4, 0).Normalized(), Vector3D(0.6, 0.8, 0));
}

TEST(Vector3DTest, NormalizeNegativeCorrectness) {
    ExpectVectorNear(Vector3D(0, -4, 0).Normalized(), Vector3D(0, -1, 0));
    Vector3D v(-3, -4, 0);
    auto v1 = v.Normalized();

    std::cout << "v.x = " << v1.x << " v.y = " << v1.y << " v.z = " << v1.z << std::endl;

    ExpectVectorNear(Vector3D(-3, -4, 0).Normalized(), Vector3D(-0.6, -0.8, 0));
}


