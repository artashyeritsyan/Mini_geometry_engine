#include <gtest/gtest.h>


#include "Exception/exception.hpp"
#include "Models/line.hpp"
#include "Part.hpp"


TEST(PartTest, CreationTest) {
    Part part;

    EXPECT_THROW(part.CreatePoint(Vector3D(0, 0, 0)), EngineException);

    part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 5);
    EXPECT_THROW(part.CreatePoint(Vector3D(1, 1, 5)), EngineException);

    part.CreatePoint(Vector3D(2, 2, 0));
    EXPECT_EQ(part.GetObject(2).GetType(), ObjectType::Point);
}


TEST(PartTest, UpdateTest) {
    Part part;

    part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 16);
    EXPECT_THROW(part.CreateLine(Vector3D(2, 2, 0), Vector3D(3, 3, 3)), EngineException);
    EXPECT_THROW(part.CreateLine(Vector3D(2, 2, 0), Vector3D(2, 2, 0)), EngineException);

    const unsigned int lineId = part.CreateLine(Vector3D(2, 2, 0), Vector3D(7, 2, 0));

    EXPECT_THROW(part.UpdateLine(lineId, Vector3D(2, 2, 0), Vector3D(2, 2, 0)), EngineException);
    EXPECT_THROW(part.UpdateLine(lineId, Vector3D(2, 2, 0), Vector3D(2, 2, 0.1)), EngineException);
    EXPECT_THROW(part.UpdateLine(lineId, Vector3D(4, 5, 0), Vector3D(15, 15, 0)), EngineException);

    const Line& line = dynamic_cast<const Line&>(part.GetObject(lineId));
    EXPECT_NEAR(line.GetStartPos().x, 2, EPSILON);
    EXPECT_NEAR(line.GetStartPos().y, 2, EPSILON);
    EXPECT_NEAR(line.GetStartPos().z, 0, EPSILON);
    EXPECT_NEAR(line.GetEndPos().x, 7, EPSILON);
    EXPECT_NEAR(line.GetEndPos().y, 2, EPSILON);
    EXPECT_NEAR(line.GetEndPos().z, 0, EPSILON);

    EXPECT_EQ(part.UpdateLine(lineId, Vector3D(4, 7, 0), Vector3D(4, 1, 0)), lineId);

    EXPECT_NEAR(line.GetStartPos().x, 4, EPSILON);
    EXPECT_NEAR(line.GetStartPos().y, 7, EPSILON);
    EXPECT_NEAR(line.GetStartPos().z, 0, EPSILON);
    EXPECT_NEAR(line.GetEndPos().x, 4, EPSILON);
    EXPECT_NEAR(line.GetEndPos().y, 1, EPSILON);
    EXPECT_NEAR(line.GetEndPos().z, 0, EPSILON);
}

TEST(PartTest, PlanesActivateAndDeactivateTest) {
    Part part;

    part.CreatePlane(Vector3D(0, 0, 0), PlaneDirection::Front, 16);
    part.CreateLine(Vector3D(2, 2, 0), Vector3D(7, 2, 0));
    part.DeactivatePlane();
    EXPECT_THROW(part.DeactivatePlane(), EngineException);
    
    part.CreatePlane(Vector3D(5, 5, 0), PlaneDirection::Front, 100);
    EXPECT_THROW(part.ActivatePlane(1), EngineException);
    EXPECT_THROW(part.UpdateLine(2, Vector3D(2, 2, 0), Vector3D(1, 1, 0)), EngineException);
    
    part.DeactivatePlane();
    EXPECT_THROW(part.ActivatePlane(2), EngineException);

    part.ActivatePlane(1);
    part.UpdateLine(2, Vector3D(1, 2, 0), Vector3D(3, 4, 0));

    const Line& line = dynamic_cast<const Line&>(part.GetObject(2));
    
    EXPECT_NEAR(line.GetStartPos().x, 1, EPSILON);
    EXPECT_NEAR(line.GetStartPos().y, 2, EPSILON);
    EXPECT_NEAR(line.GetStartPos().z, 0, EPSILON);
    EXPECT_NEAR(line.GetEndPos().x, 3, EPSILON);
    EXPECT_NEAR(line.GetEndPos().y, 4, EPSILON);
    EXPECT_NEAR(line.GetEndPos().z, 0, EPSILON);
}