#include "Models/plane.hpp"

Plane::Plane(unsigned int id, const Vector3D& position, Direction direction, double size)
        : Object(id, ObjectType::Plane), position(position), direction(direction), size(size) {}

void Plane::AddShape(unsigned int shapeId) {
    shapeIds.insert(shapeId);
}

void Plane::RemoveShape(unsigned int shapeId) {
    shapeIds.erase(shapeId);
}

const std::set<unsigned int>& Plane::GetShapeIds() const {
    return shapeIds;
}
