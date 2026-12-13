#include <gtest/gtest.h>

#include "Exception/exception.hpp"
#include "Models/circle.hpp"
#include "Part.hpp"

TEST(PartTest, ShapesNeedAPlane) {
    Part part;
    EXPECT_THROW(part.CreatePoint({0, 0, 0}), EngineException);
}

TEST(PartTest, PlanesAndShapesShareOneIdCounter) {
    Part part;
    const unsigned int plane  = part.CreatePlane({0, 0, 0}, Direction::Front, 10);
    const unsigned int point  = part.CreatePoint({1, 1, 0});
    const unsigned int plane2 = part.CreatePlane({0, 0, 5}, Direction::Front, 10);
    const unsigned int circle = part.CreateCircle({0, 0, 0}, 4);

    EXPECT_EQ(plane, 1u);
    EXPECT_EQ(point, 2u);
    EXPECT_EQ(plane2, 3u);
    EXPECT_EQ(circle, 4u);

    EXPECT_EQ(part.GetType(plane2), ObjectType::Plane);
    EXPECT_EQ(part.GetType(circle), ObjectType::Circle);
    EXPECT_DOUBLE_EQ(static_cast<Circle&>(part.GetShape(circle)).GetDiameter(), 4);
}

TEST(PartTest, ShapesGoToTheCurrentPlane) {
    Part part;
    const unsigned int a = part.CreatePlane({0, 0, 0}, Direction::Front, 10);
    const unsigned int b = part.CreatePlane({0, 0, 0}, Direction::Top, 10);
    part.CreateLine({0, 0, 0}, {3, 4, 0});
    part.SelectPlane(a);
    part.CreatePoint({1, 0, 0});

    EXPECT_EQ(part.GetPlane(a).GetShapeIds().size(), 1u);
    EXPECT_EQ(part.GetPlane(b).GetShapeIds().size(), 1u);
}

TEST(PartTest, FailedCreateUsesNoId) {
    Part part;
    part.CreatePlane({0, 0, 0}, Direction::Front, 10);
    EXPECT_THROW(part.CreateCircle({0, 0, 0}, 0), EngineException);
    EXPECT_EQ(part.CreatePoint({0, 0, 0}), 2u);
}

TEST(PartTest, RemoveShape) {
    Part part;
    const unsigned int plane = part.CreatePlane({0, 0, 0}, Direction::Front, 10);
    const unsigned int point = part.CreatePoint({0, 0, 0});

    part.Remove(point);
    EXPECT_THROW(part.GetType(point), EngineException);
    EXPECT_TRUE(part.GetPlane(plane).GetShapeIds().empty());
    EXPECT_THROW(part.Remove(point), EngineException);
}

TEST(PartTest, RemovePlaneRemovesItsShapes) {
    Part part;
    const unsigned int plane = part.CreatePlane({0, 0, 0}, Direction::Front, 10);
    const unsigned int point = part.CreatePoint({0, 0, 0});

    part.Remove(plane);
    EXPECT_THROW(part.GetType(plane), EngineException);
    EXPECT_THROW(part.GetType(point), EngineException);
    EXPECT_THROW(part.GetActivePlane(), EngineException);
    EXPECT_EQ(part.CreatePlane({0, 0, 0}, Direction::Front, 10), 3u);
}

TEST(PartTest, WrongTypeLookupsThrow) {
    Part part;
    const unsigned int plane = part.CreatePlane({0, 0, 0}, Direction::Front, 10);
    const unsigned int point = part.CreatePoint({0, 0, 0});

    EXPECT_THROW(part.GetShape(plane), EngineException);
    EXPECT_THROW(part.GetPlane(point), EngineException);
    EXPECT_THROW(part.SelectPlane(point), EngineException);
    EXPECT_THROW(part.GetType(99), EngineException);
}
