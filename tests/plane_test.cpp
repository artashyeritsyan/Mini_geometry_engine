#include <gtest/gtest.h>


#include "Exception/exception.hpp"
#include "Models/plane.hpp"

TEST(PlaneTest, SizeMustBePositive) {
    EXPECT_THROW(Plane(1, {0, 0, 0}, Direction::Front, -1), EngineException);
    EXPECT_THROW(Plane(1, {0, 0, 0}, Direction::Front, 0), EngineException);
    EXPECT_NO_THROW(Plane(1, {0, 0, 0}, Direction::Front, EPSILON / 2));
}

TEST(PlaneTest, BoundaryAllowsRoundingWithinEpsilon) {
    Plane plane(1, {0, 0, 0}, Direction::Front, 10);
    EXPECT_NO_THROW(plane.BoundaryCheck({5 + EPSILON / 2, 0, 0}));
    EXPECT_THROW(plane.BoundaryCheck({5 + 2 * EPSILON, 0, 0}), EngineException);
    EXPECT_NO_THROW(plane.BoundaryCheck({0, -4 - EPSILON / 2, 0}, 2));
    EXPECT_THROW(plane.BoundaryCheck({0, -4 - 2 * EPSILON, 0}, 2), EngineException);
}
