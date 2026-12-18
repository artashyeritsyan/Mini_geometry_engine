#include "Part.hpp"

#include <string>

#include "Exception/exception.hpp"
#include "Models/circle.hpp"
#include "Models/line.hpp"
#include "Models/point.hpp"

unsigned int Part::CreatePlane(const Vector3D& position, Direction direction, double size)
{
    if (activePlaneId != 0) {
        throw EngineException(ErrorCode::HaveAnActivePlane, "Deactivate the current plane before creating a new one");
    }

    objects[nextId] = std::make_unique<Plane>(nextId, position, direction, size);
    
    planes.push_back(nextId);
    activePlaneId = nextId;

    return nextId++;
}

unsigned int Part::CreatePoint(const Vector3D& position)
{
    Plane& plane = GetActivePlane();

    // Vector3D bounds = plane

    plane.BoundaryCheck(position);

    objects[nextId] = std::make_unique<Point>(nextId, position);
    plane.AddShape(nextId);

    return nextId++;
}

unsigned int Part::CreateLine(const Vector3D& start, const Vector3D& end)
{
    Plane& plane = GetActivePlane();

    plane.BoundaryCheck(start);
    plane.BoundaryCheck(end);

    objects[nextId] = std::make_unique<Line>(nextId, start, end);
    plane.AddShape(nextId);

    return nextId++;
}

unsigned int Part::CreateCircle(const Vector3D& position, double diameter)
{
    Plane& plane = GetActivePlane();

    plane.BoundaryCheck(position, diameter);

    objects[nextId] = std::make_unique<Circle>(nextId, position, diameter);
    plane.AddShape(nextId);

    return nextId++;
}

unsigned int Part::UpdatePoint(unsigned int id, const Vector3D &position)
{
    auto* point = dynamic_cast<Point*>(&GetObject(id));

    if (!point) {
        throw EngineException(ErrorCode::WrongObjectType, "Object is not a point");
    }

    Plane& plane = GetActivePlane();

    if (!plane.IsContain(id)) {
        throw EngineException(ErrorCode::OutsideActivePlane, "Object is not in the active plane");
    }

    plane.BoundaryCheck(position);

    point->SetPosition(position);

    return id;
}

unsigned int Part::UpdateLine(unsigned int id, const Vector3D &start, const Vector3D &end)
{
    auto* line = dynamic_cast<Line*>(&GetObject(id));

    if (!line) {
        throw EngineException(ErrorCode::WrongObjectType, "Object is not a line");
    }
    
    Plane& plane = GetActivePlane();

    if (!plane.IsContain(id)) {
        throw EngineException(ErrorCode::OutsideActivePlane, "Object is not in the active plane");
    }

    plane.BoundaryCheck(start);
    plane.BoundaryCheck(end);

    line->SetPositions(start, end);

    return id;
}

unsigned int Part::UpdateCircle(unsigned int id, const Vector3D &position, double diameter)
{
    auto* circle = dynamic_cast<Circle*>(&GetObject(id));
    
    if (!circle) {
        throw EngineException(ErrorCode::WrongObjectType, "Object is not a circle");
    }
    
    Plane& plane = GetActivePlane();

    if (!plane.IsContain(id)) {
        throw EngineException(ErrorCode::OutsideActivePlane, "Object is not in the active plane");
    }


    /// TODO: Ask about correctness of creating new object instead of update parameters
    Circle updatedCircle(id, position, diameter);
    plane.BoundaryCheck(position, diameter);

    *circle = updatedCircle;

    return id;
}

unsigned int Part::DeactivatePlane()
{
    GetActivePlane();
    unsigned int deactivated = activePlaneId;
    activePlaneId = 0;

    return deactivated;
}

unsigned int Part::ActivatePlane(unsigned int id)
{
    if (activePlaneId != 0) {
        throw EngineException(ErrorCode::HaveAnActivePlane, "Deactivate current plane to Activate another one");
    }

    GetPlane(id);  // Just checking that it is a plane before activating
    activePlaneId = id;

    return id;
}

void Part::Remove(unsigned int id)
{
    if (GetType(id) == ObjectType::Plane) {
        for (auto& shapeId : GetPlane(id).GetShapeIds()) {
            objects.erase(shapeId);
        }

        if (activePlaneId == id) {
            activePlaneId = 0;
        }
    }
    else {
        for (auto& object : objects) {
            if (object.second->GetType() == ObjectType::Plane) {
                static_cast<Plane&>(*object.second).RemoveShape(id);
            }
        }
    }

    objects.erase(id);
}

Object& Part::GetObject(unsigned int id)
{
    if (objects.find(id) == objects.end()) {
        throw EngineException(ErrorCode::ObjectNotFound, "Object " + std::to_string(id) + " does not exist");
    }

    return *objects[id];
}

ObjectType Part::GetType(unsigned int id)
{
    return GetObject(id).GetType();
}

Plane& Part::GetPlane(unsigned int id)
{
    if (GetType(id) != ObjectType::Plane) {
        throw EngineException(ErrorCode::WrongObjectType, "Object " + std::to_string(id) + " is not a plane");
    }

    return static_cast<Plane&>(GetObject(id));
}

Shape& Part::GetShape(unsigned int id)
{
    if (GetType(id) == ObjectType::Plane) {
        throw EngineException(ErrorCode::WrongObjectType, "Object " + std::to_string(id) + " is not a shape");
    }

    return static_cast<Shape&>(GetObject(id));
}

Plane& Part::GetActivePlane()
{
    if (activePlaneId == 0) {
        throw EngineException(ErrorCode::NoActivePlane, "No active plane");
    }

    return GetPlane(activePlaneId);
}
