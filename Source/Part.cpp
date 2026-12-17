#include "Part.hpp"

#include <string>

#include "Exception/exception.hpp"
#include "Models/circle.hpp"
#include "Models/line.hpp"
#include "Models/point.hpp"

unsigned int Part::CreatePlane(const Vector3D& position, Direction direction, double size)
{
    objects[nextId] = std::make_unique<Plane>(nextId, position, direction, size);
    
    planes.push_back(nextId);
    activePlaneId = nextId;

    return nextId++;
}

void Part::SelectPlane(unsigned int id)
{
    GetPlane(id);
    activePlaneId = id;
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
    auto* point = dynamic_cast<Point*>(objects.at(id).get());

    if (!point) {
        throw EngineException("Object is not a point");
    }

    point->SetPosition(position);
}

unsigned int Part::UpdateLine(unsigned int id, const Vector3D &start, const Vector3D &end)
{
    auto* line = dynamic_cast<Line*>(objects.at(id).get());

    if (!line) {
        throw EngineException("Object is not a point");
    }
    
    line->SetStartPos(start);
    line->SetEndPos(end);
}

unsigned int Part::UpdateCircle(unsigned int id, const Vector3D &position, double diameter)
{
    auto* circle = dynamic_cast<Circle*>(objects.at(id).get());
    
    if (!circle) {
        throw EngineException("Object is not a point");
    }
    
    circle->SetPosition(position);
    circle->SetDiameter(diameter);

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
        throw EngineException("Object " + std::to_string(id) + " does not exist");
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
        throw EngineException("Object " + std::to_string(id) + " is not a plane");
    }

    return static_cast<Plane&>(GetObject(id));
}

Shape& Part::GetShape(unsigned int id)
{
    if (GetType(id) == ObjectType::Plane) {
        throw EngineException("Object " + std::to_string(id) + " is not a shape");
    }

    return static_cast<Shape&>(GetObject(id));
}

Plane& Part::GetActivePlane()
{
    if (activePlaneId == 0) {
        throw EngineException("No active plane");
    }

    return GetPlane(activePlaneId);
}
