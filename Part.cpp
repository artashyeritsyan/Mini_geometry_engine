#include "Part.hpp"

#include <string>

#include "Exception/exception.hpp"
#include "Models/circle.hpp"
#include "Models/line.hpp"
#include "Models/point.hpp"

ObjectId Part::CreatePlane(const Vector3D& position, Direction direction, double size)
{
    objects[nextId] = std::make_unique<Plane>(nextId, position, direction, size);
    currentPlaneId = nextId;

    return nextId++;
}

void Part::SelectPlane(ObjectId id)
{
    GetPlane(id);
    currentPlaneId = id;
}

ObjectId Part::CreatePoint(const Vector3D& position)
{
    Plane& plane = GetCurrentPlane();
    objects[nextId] = std::make_unique<Point>(nextId, position);
    plane.AddShape(nextId);

    return nextId++;
}

ObjectId Part::CreateLine(const Vector3D& start, const Vector3D& end)
{
    Plane& plane = GetCurrentPlane();
    objects[nextId] = std::make_unique<Line>(nextId, start, end);
    plane.AddShape(nextId);

    return nextId++;
}

ObjectId Part::CreateCircle(const Vector3D& position, double diameter)
{
    Plane& plane = GetCurrentPlane();
    objects[nextId] = std::make_unique<Circle>(nextId, position, diameter);
    plane.AddShape(nextId);

    return nextId++;
}

void Part::Remove(ObjectId id)
{
    if (GetType(id) == ObjectType::Plane) {
        for (ObjectId shapeId : GetPlane(id).GetShapeIds()) {
            objects.erase(shapeId);
        }

        if (currentPlaneId == id) {
            currentPlaneId = 0;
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

Object& Part::GetObject(ObjectId id)
{
    if (objects.find(id) == objects.end()) {
        throw EngineException("Object " + std::to_string(id) + " does not exist");
    }

    return *objects[id];
}

ObjectType Part::GetType(ObjectId id)
{
    return GetObject(id).GetType();
}

Plane& Part::GetPlane(ObjectId id)
{
    if (GetType(id) != ObjectType::Plane) {
        throw EngineException("Object " + std::to_string(id) + " is not a plane");
    }

    return static_cast<Plane&>(GetObject(id));
}

Shape& Part::GetShape(ObjectId id)
{
    if (GetType(id) == ObjectType::Plane) {
        throw EngineException("Object " + std::to_string(id) + " is not a shape");
    }

    return static_cast<Shape&>(GetObject(id));
}

Plane& Part::GetCurrentPlane()
{
    if (currentPlaneId == 0) {
        throw EngineException("No plane is selected");
    }

    return GetPlane(currentPlaneId);
}
