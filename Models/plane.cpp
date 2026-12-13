#include "plane.hpp"

Plane::Plane(ObjectId id, const Vector3D& position, Direction direction, double size)
        : Object(id, ObjectType::Plane), position(position), direction(direction), size(size) {}

void Plane::AddShape(ObjectId shapeId) {
    shapeIds.insert(shapeId);
}

void Plane::RemoveShape(ObjectId shapeId) {
    shapeIds.erase(shapeId);
}

const std::set<ObjectId>& Plane::GetShapeIds() const {
    return shapeIds;
}
