#include <gtest/gtest.h>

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
    ExpectVectorNear(Vector3D(-3, -4, 0).Normalized(), Vector3D(-0.6, -0.8, 0));
}

TEST(Vector3DTest, DotProductCheck) {
    Vector3D a(1, 2, 3);
    Vector3D b(4, 5, 6);

    EXPECT_NEAR(a.Dot(b), 32, EPSILON);
    EXPECT_NEAR(b.Dot(a), 32, EPSILON);
}

TEST(Vector3DTest, PerpendicularVectorsChecl) {
    Vector3D a(3, 4, 0);
    Vector3D b(-4, 3, 0);

    EXPECT_NEAR(a.Dot(b), 0, EPSILON);
}

TEST(Vector3DTest, OpositeVectorsCHeck) {
    Vector3D a(0, 0, 1);
    Vector3D b(0, 0, -1);

    EXPECT_NEAR(a.Dot(b), -1, EPSILON);
}

TEST(Vector3DTest, VectorsSumCheck) {
    Vector3D a(1, -2, 3);
    Vector3D b(4, 5, -6);

    ExpectVectorNear(a + b, Vector3D(5, 3, -3));
}

TEST(Vector3DTest, VectorsSubtractionCheck) {
    Vector3D a(1, -2, 3);
    Vector3D b(4, 5, -6);

    ExpectVectorNear(a - b, Vector3D(-3, -7, 9));
}

TEST(Vector3DTest, NormalizeUnderEpsilon) {
    EXPECT_THROW(Vector3D(EPSILON / 2, 0, 0).Normalized(), EngineException);
}

TEST(Vector3DTest, NormalizedLengthCheck) {
    Vector3D vector(2, -3, 6);

    EXPECT_NEAR(vector.Normalized().Length(), 1, EPSILON);
    EXPECT_NEAR(vector.Length(), 7, EPSILON);
}
