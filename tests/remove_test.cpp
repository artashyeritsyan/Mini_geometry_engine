#include <gtest/gtest.h>

#include "Exception/exception.hpp"
#include "Part.hpp"

TEST(RemoveTest, SingleShapeCheck) {
    Part part;
    part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int pointId = part.CreatePoint(Vector3D(1, 1, 0));

    part.Remove(pointId);

    EXPECT_THROW(part.GetObject(pointId), EngineException);
    EXPECT_FALSE(part.GetPlane().ContainsShape(pointId));
}

TEST(RemoveTest, MultiplePointsCheck) {
    Part part;
    part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int point1Id = part.CreatePoint(Vector3D(1, 1, 0));
    unsigned int point2Id = part.CreatePoint(Vector3D(2, 2, 0));
    unsigned int circleId = part.CreateCircle(Vector3D(0, 0, 0), 3);

    part.Remove({point2Id, point1Id});

    EXPECT_THROW(part.GetObject(point1Id), EngineException);
    EXPECT_THROW(part.GetObject(point2Id), EngineException);

    EXPECT_EQ(part.GetPlane().GetShapeIds().size(), 1);
    EXPECT_TRUE(part.GetPlane().ContainsShape(circleId));

}

TEST(RemoveTest, DifferentShapeTypes) {
    Part part;
    part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int pointId = part.CreatePoint(Vector3D(1, 1, 0));
    unsigned int lineId = part.CreateLine(Vector3D(0, 0, 0), Vector3D(2, 2, 0));
    unsigned int circleId = part.CreateCircle(Vector3D(0, 0, 0), 3);

    part.Remove({circleId, pointId, lineId});

    EXPECT_THROW(part.GetObject(pointId), EngineException);
    EXPECT_THROW(part.GetObject(lineId), EngineException);
    EXPECT_THROW(part.GetObject(circleId), EngineException);

    EXPECT_TRUE(part.GetPlane().GetShapeIds().empty());
}

TEST(RemoveTest, SinglePlaneWithObjectsCheck) {
    Part part;
    unsigned int planeId = part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int pointId = part.CreatePoint(Vector3D(1, 1, 0));
    unsigned int lineId = part.CreateLine(Vector3D(0, 0, 0), Vector3D(2, 2, 0));
    part.DeactivatePlane();

    part.Remove(planeId);

    EXPECT_THROW(part.GetObject(planeId), EngineException);
    EXPECT_THROW(part.GetObject(pointId), EngineException);
    EXPECT_THROW(part.GetObject(lineId), EngineException);
}

TEST(RemoveTest, MultiplePlanesWithShapesCheck) {
    Part part;
    unsigned int firstPlaneId = part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int pointId = part.CreatePoint(Vector3D(1, 1, 0));
    part.DeactivatePlane();

    unsigned int secondPlaneId = part.CreatePlane(Vector3D(3, 4, 0), PlaneDirection::Front, 100);
    unsigned int circleId = part.CreateCircle(Vector3D(0, 0, 0), 3);
    part.DeactivatePlane();

    unsigned int thirdPlaneId = part.CreatePlane(Vector3D(5, 6, 0), PlaneDirection::Front, 100);
    unsigned int lineId = part.CreateLine(Vector3D(0, 0, 0), Vector3D(2, 2, 0));
    part.DeactivatePlane();

    part.Remove({thirdPlaneId, firstPlaneId});

    EXPECT_THROW(part.GetObject(firstPlaneId), EngineException);
    EXPECT_THROW(part.GetObject(pointId), EngineException);
    EXPECT_THROW(part.GetObject(thirdPlaneId), EngineException);
    EXPECT_THROW(part.GetObject(lineId), EngineException);
    
    EXPECT_TRUE(part.GetPlane(secondPlaneId).ContainsShape(circleId));
    EXPECT_EQ(part.GetType(circleId), ObjectType::Circle);
}

TEST(RemoveTest, RemoveDuplicateObjectsCheck) {
    Part part;
    unsigned int planeId = part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    
    unsigned int pointId = part.CreatePoint(Vector3D(1, 1, 0));
    unsigned int circleId = part.CreateCircle(Vector3D(0, 0, 0), 3);

    EXPECT_THROW(part.Remove({pointId, circleId, pointId}), EngineException);

    EXPECT_EQ(part.GetPlane().GetId(), planeId);
    EXPECT_TRUE(part.GetPlane(planeId).ContainsShape(pointId));
    EXPECT_EQ(part.GetType(pointId), ObjectType::Point);

    EXPECT_TRUE(part.GetPlane(planeId).ContainsShape(circleId));
    EXPECT_EQ(part.GetType(circleId), ObjectType::Circle);
}


TEST(RemoveTest, MissingShapeErrorCheck) {
    Part part;
    unsigned int planeId = part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    
    unsigned int pointId = part.CreatePoint(Vector3D(1, 1, 0));
    unsigned int circleId = part.CreateCircle(Vector3D(0, 0, 0), 3);

    EXPECT_THROW(part.Remove({pointId, circleId, 12}), EngineException);

    EXPECT_EQ(part.GetPlane().GetId(), planeId);
    
    EXPECT_TRUE(part.GetPlane(planeId).ContainsShape(pointId));
    EXPECT_TRUE(part.GetPlane(planeId).ContainsShape(circleId));
}

TEST(RemoveTest, ShapeAndPlaneTest) {
    Part part;
    unsigned int planeId = part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int pointId = part.CreatePoint(Vector3D(1, 1, 0));

    EXPECT_THROW(part.Remove({pointId, planeId}), EngineException);

    EXPECT_EQ(part.GetPlane().GetId(), planeId);
    EXPECT_TRUE(part.GetPlane(planeId).ContainsShape(pointId));
}

TEST(RemoveTest, WronggPlaneShapesDeletionTest) {
    Part part;
    unsigned int planeId = part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int pointId = part.CreatePoint(Vector3D(1, 1, 0));
    part.DeactivatePlane();

    unsigned int otherPlaneId = part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int circleId = part.CreateCircle(Vector3D(0, 0, 0), 3);

    EXPECT_THROW(part.Remove({circleId, pointId}), EngineException);

    EXPECT_EQ(part.GetPlane().GetId(), otherPlaneId);
    
    EXPECT_TRUE(part.GetPlane(planeId).ContainsShape(pointId));
    EXPECT_TRUE(part.GetPlane(otherPlaneId).ContainsShape(circleId));
}

TEST(RemoveTest, WrongPlaneDeletionKeepsTheShapesTest) {
    Part part;
    unsigned int planeId = part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int pointId = part.CreatePoint(Vector3D(1, 1, 0));
    part.DeactivatePlane();

    unsigned int otherPlaneId = part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 100);
    unsigned int circleId = part.CreateCircle(Vector3D(0, 0, 0), 3);
    part.DeactivatePlane();

    EXPECT_THROW(part.Remove({planeId, otherPlaneId, 999}), EngineException);

    EXPECT_THROW(part.GetPlane(), EngineException);

    EXPECT_EQ(part.GetType(planeId), ObjectType::Plane);
    EXPECT_EQ(part.GetType(otherPlaneId), ObjectType::Plane);

    EXPECT_TRUE(part.GetPlane(planeId).ContainsShape(pointId));
    EXPECT_TRUE(part.GetPlane(otherPlaneId).ContainsShape(circleId));
}
