#include "Part.hpp"

#include <exception>
#include <string>
#include <utility>

#include "Exception/exception.hpp"
#include "Models/circle.hpp"
#include "Models/line.hpp"
#include "Models/point.hpp"

unsigned int Part::CreatePlane(const Vector3D& position, Direction direction, double size)
{
    if (activePlaneId != 0) {
        throw EngineException(ErrorCode::HaveAnActivePlane, "Deactivate the current plane before creating a new one");
    }

    activePlaneId = RegisterObject(std::make_unique<Plane>(nextId, position, direction, size));

    return activePlaneId;
}

unsigned int Part::RegisterObject(std::unique_ptr<Object> object, Plane* plane)
{
    if (nextId == 0) {
        throw EngineException(ErrorCode::InvalidId, "No more object IDs are available");
    }

    try {
        objects[nextId] = std::move(object);

        if (plane) {
            plane->AddShape(nextId);
        }
    }
    catch (const std::exception& e) {
        objects.erase(nextId);
        throw EngineException(ErrorCode::InternalError,
            "Failed to register object " + std::to_string(nextId) + ": " + e.what());
    }

    return nextId++;
}

unsigned int Part::CreatePoint(const Vector3D& position)
{
    Plane& plane = GetPlane();

    plane.BoundaryCheck(position);

    return RegisterObject(std::make_unique<Point>(nextId, position), &plane);
}

unsigned int Part::CreateLine(const Vector3D& start, const Vector3D& end)
{
    Plane& plane = GetPlane();

    plane.ValidateLine(start, end);

    return RegisterObject(std::make_unique<Line>(nextId, start, end), &plane);
}

unsigned int Part::CreateCircle(const Vector3D& position, double radius)
{
    Plane& plane = GetPlane();

    auto circle = std::make_unique<Circle>(nextId, position, radius);
    plane.BoundaryCheck(position, radius);

    return RegisterObject(std::move(circle), &plane);
}

unsigned int Part::UpdatePoint(unsigned int id, const Vector3D& position)
{
    Point* point = dynamic_cast<Point*>(GetObjectPtr(id));

    if (!point) {
        throw EngineException(ErrorCode::WrongObjectType, "Object " + std::to_string(id) + " is not a point");
    }

    const Plane& plane = GetPlane();

    plane.CheckShape(id);
    plane.BoundaryCheck(position);
    point->SetPosition(position);
    return id;
}

unsigned int Part::UpdateLine(unsigned int id, const Vector3D& start, const Vector3D& end)
{
    Line* line = dynamic_cast<Line*>(GetObjectPtr(id));

    if (!line) {
        throw EngineException(ErrorCode::WrongObjectType, "Object " + std::to_string(id) + " is not a line");
    }

    const Plane& plane = GetPlane();

    plane.CheckShape(id);
    plane.ValidateLine(start, end);
    line->SetPositions(start, end);
    return id;
}

unsigned int Part::UpdateCircle(unsigned int id, const Vector3D& position, double radius)
{
    Circle* circle = dynamic_cast<Circle*>(GetObjectPtr(id));

    if (!circle) {
        throw EngineException(ErrorCode::WrongObjectType, "Object " + std::to_string(id) + " is not a circle");
    }

    const Plane& plane = GetPlane();

    plane.CheckShape(id);
    Circle::ValidateRadius(radius);
    plane.BoundaryCheck(position, radius);
    circle->SetRadius(radius);
    circle->SetPosition(position);
    return id;
}

unsigned int Part::DeactivatePlane()
{
    const unsigned int id = ActivePlaneId();
    activePlaneId = 0;
    return id;
}

unsigned int Part::ActivatePlane(unsigned int id)
{
    if (id == 0) {
        throw EngineException(ErrorCode::InvalidId, "Plane ID cannot be 0");
    }

    if (activePlaneId != 0) {
        throw EngineException(ErrorCode::HaveAnActivePlane, "Deactivate current plane to Activate another one");
    }
    activePlaneId = GetPlane(id).GetId();
    return id;
}

void Part::Remove(unsigned int id)
{
    auto it = objects.find(id);

    if (it == objects.end()) {
        throw EngineException(ErrorCode::ObjectNotFound, "Object " + std::to_string(id) + " does not exist");
    }

    if (auto* plane = dynamic_cast<Plane*>(it->second.get())) {
        if (activePlaneId != 0) {
            throw EngineException(ErrorCode::HaveAnActivePlane, "Deactivate the current plane before removing a plane");
        }

        for (unsigned int shapeId : plane->GetShapeIds()) {
            if (shapeId != id) {
                objects.erase(shapeId);
            }
        }
    }
    else if (!GetPlane().RemoveShape(id)) {
        throw EngineException(ErrorCode::OutsideActivePlane, "Object is not in the active plane");
    }
    objects.erase(it);
}

Object* Part::GetObjectPtr(unsigned int id) const
{
    auto it = objects.find(id);
    if (it == objects.end()) {
        throw EngineException(ErrorCode::ObjectNotFound, "Object " + std::to_string(id) + " does not exist");
    }

    return it->second.get();
}

const Object& Part::GetObject(unsigned int id) const
{
    return *GetObjectPtr(id);
}

ObjectType Part::GetType(unsigned int id) const
{
    return GetObject(id).GetType();
}

Plane& Part::GetPlane(unsigned int id)
{
    if (id == 0) {
        id = ActivePlaneId();
    }

    Plane* plane = dynamic_cast<Plane*>(GetObjectPtr(id));

    if (!plane) {
        throw EngineException(ErrorCode::WrongObjectType, "Object " + std::to_string(id) + " is not a plane");
    }

    return *plane;
}

const Shape& Part::GetShape(unsigned int id) const
{
    const Shape* shape = dynamic_cast<const Shape*>(GetObjectPtr(id));

    if (!shape) {
        throw EngineException(ErrorCode::WrongObjectType, "Object " + std::to_string(id) + " is not a shape");
    }

    return *shape;
}

unsigned int Part::ActivePlaneId() const
{
    if (activePlaneId == 0) {
        throw EngineException(ErrorCode::NoActivePlane, "No active plane");
    }
    return activePlaneId;
}
