#include <gtest/gtest.h>


#include "Exception/exception.hpp"
#include "Models/line.hpp"
#include "Part.hpp"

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



TEST(LineTest, RejectsLengthsUnderEpsilon) {
    Line line(1, {0, 0, 0}, {1, 0, 0});
    EXPECT_THROW(line.SetPositions({0, 0, 0}, {EPSILON / 2, 0, 0}), EngineException);
    EXPECT_NEAR(line.Length(), 1, EPSILON);
    EXPECT_NO_THROW(line.SetPositions({0, 0, 0}, {EPSILON, 0, 0}));
}

TEST(LineTest, HorizontalLineCheck) {
    Line line(1, Vector3D(-3, 2, 0), Vector3D(4, 2, 0));

    EXPECT_NEAR(line.Length(), 7, EPSILON);
}

TEST(LineTest, VerticalLineCheck) {
    Line line(1, Vector3D(1, 4, 0), Vector3D(1, -2, 0));

    EXPECT_NEAR(line.Length(), 6, EPSILON);
}


TEST(LineTest, SwapPositionCheck) {
    Line line(1, Vector3D(0, 0, 0), Vector3D(3, 4, 0));

    line.SetPositions(Vector3D(3, 4, 0), Vector3D(0, 0, 0));

    EXPECT_NEAR(line.Length(), 5, EPSILON);
    EXPECT_NEAR(line.Direction().x, -3, EPSILON);
    EXPECT_NEAR(line.Direction().y, -4, EPSILON);
}


TEST(LineTest, DirectionAfterUpdate) {
    Line line(1, Vector3D(0, 0, 0), Vector3D(3, 4, 0));

    line.SetPositions(Vector3D(1, 2, 3), Vector3D(3, -1, 9));

    EXPECT_NEAR(line.Direction().x, 2, EPSILON);
    EXPECT_NEAR(line.Direction().y, -3, EPSILON);
    EXPECT_NEAR(line.Direction().z, 6, EPSILON);
    EXPECT_NEAR(line.Length(), 7, EPSILON);
}



TEST(LineTest, InvalidUpdatePreservesEndpoints) {
    Part part;
    part.CreatePlane(Vector3D(0, 0, 0), Direction::Front, 100);
    unsigned int id = part.CreateLine(Vector3D(1, 2, 0), Vector3D(4, 5, 0));

    EXPECT_THROW(part.UpdateLine(id, Vector3D(7, 8, 0), Vector3D(7, 8, 9)), EngineException);

    const Line& line = dynamic_cast<const Line&>(part.GetObject(id));
    EXPECT_NEAR(line.GetStartPos().x, 1, EPSILON);
    EXPECT_NEAR(line.GetStartPos().y, 2, EPSILON);
    EXPECT_NEAR(line.GetStartPos().z, 0, EPSILON);
    EXPECT_NEAR(line.GetEndPos().x, 4, EPSILON);
    EXPECT_NEAR(line.GetEndPos().y, 5, EPSILON);
    EXPECT_NEAR(line.GetEndPos().z, 0, EPSILON);
}
