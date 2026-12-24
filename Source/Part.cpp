#include "Part.hpp"

#include <exception>
#include <set>
#include <string>
#include <utility>

#include "Exception/exception.hpp"
#include "Models/circle.hpp"
#include "Models/line.hpp"
#include "Models/point.hpp"
#include "Topology/topology.hpp"

unsigned int Part::CreatePlane(const Vector3D& position, PlaneDirection direction, double size)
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
    GetPlane(id);
    activePlaneId = id;

    return id;
}

void Part::Remove(unsigned int id)
{
    Remove(std::vector<unsigned int>{id});
}

void Part::Remove(const std::vector<unsigned int>& ids)
{
    if (ids.empty()) {
        throw EngineException(ErrorCode::InvalidCommand, "Remove requires at least one ID");
    }

    std::set<unsigned int> uniqueIds;

    for (unsigned int id : ids) {
        if (!uniqueIds.insert(id).second) {
            throw EngineException(ErrorCode::InvalidId, "Duplicate object ID " + std::to_string(id));
        }
    }

    bool hasPlanes = false;
    bool hasShapes = false;
    for (unsigned int id : ids) {
        if (GetType(id) == ObjectType::Plane) {
            hasPlanes = true;
        }
        else {
            hasShapes = true;
        }
    }

    if (hasPlanes && hasShapes) {
        throw EngineException(ErrorCode::WrongObjectType, "Cannot remove planes and shapes together");
    }

    if (hasPlanes) {
        if (activePlaneId != 0) {
            throw EngineException(ErrorCode::HaveAnActivePlane, "Deactivate the current plane before removing a plane");
        }

        std::vector<unsigned int> children;
        for (unsigned int id : ids) {
            const auto& shapeIds = GetPlane(id).GetShapeIds();
            children.insert(children.end(), shapeIds.begin(), shapeIds.end());
        }
        for (unsigned int shapeId : children) {
            objects.erase(shapeId);
        }
    }
    else {
        Plane& plane = GetPlane();
        for (unsigned int id : ids) {
            if (!plane.ContainsShape(id)) {
                throw EngineException(ErrorCode::OutsideActivePlane,
                    "Object " + std::to_string(id) + " is not in the active plane");
            }
        }
        for (unsigned int id : ids) {
            plane.RemoveShape(id);
        }
    }

    for (unsigned int id : ids) {
        objects.erase(id);
    }
}

Topology Part::Extrude(const std::vector<unsigned int> &ids, double height, ExtrudeDirection direction)
{
    Plane* plane = dynamic_cast<Plane*>(GetObjectPtr(ActivePlaneId()));

    /// TODO: Check that the extrude direction is the same or the inverese of the Active Plane
    // Just the Dot calculation of the directionNormal and the planes normal ? CHeck it


    if (ids.size() <= 0 || ids.size() == 2) {
        throw EngineException(ErrorCode::InvalidGeometry, "The provided object cant be Extrdued");
    }
    else if (ids.size() == 1) {
        if (objects[ids[0]]->GetType() == ObjectType::Circle && plane->ContainsShape(ids[0])) {
            return ExtrudeCircle(ids[0], height, direction);
        }
        else {
            throw EngineException(ErrorCode::WrongObjectType, "The provided object have a wrong type, or not in an Active plane");
        }
    }
    else {
        for (auto &id : ids) {
            if (objects[id]->GetType() != ObjectType::Line) {
                throw EngineException(ErrorCode::WrongObjectType, "Some of your provided Lines have a wrong type");
            }
            else if (!plane->ContainsShape(id)) {
                throw EngineException(ErrorCode::OutsideActivePlane, "Some of your provided Lines are not in an Active plane");
            }
        }

        return ExtrudePolygon(ids, height, direction); /// TODO: Add a return type (Topology) for this function

    }
}

Topology Part::ExtrudeCircle(unsigned int id, double height, ExtrudeDirection direction)
{
    // Topology topo;

    // Edge baseCircle(EdgeType::CircleEdge, )
    // Face baseFace()
    
}

Topology Part::ExtrudePolygon(const std::vector<unsigned int> &ids, double height, ExtrudeDirection direction) {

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
