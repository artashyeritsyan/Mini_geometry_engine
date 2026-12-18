#include "Models/plane.hpp"

#include "../../Headers/Exception/exception.hpp"

double Dot(const Vector3D& v1, const Vector3D v2) {
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

Plane::Plane(unsigned int id, const Vector3D& position, Direction direction, double size)
        : Object(id, ObjectType::Plane), position(position), direction(direction), size(size)
{
    if (!(size > 0)) {
        throw EngineException(ErrorCode::InvalidGeometry, "Plane size must be greater than 0");
    }
    if (size > MAX_PLANE_SIZE) {
        throw EngineException(ErrorCode::InvalidGeometry,
            "Plane size cannot be greater than " + std::to_string(MAX_PLANE_SIZE));
    }
}

void Plane::AddShape(unsigned int shapeId) {
    shapeIds.insert(shapeId);
}

void Plane::RemoveShape(unsigned int shapeId) {
    shapeIds.erase(shapeId);
}

const std::set<unsigned int>& Plane::GetShapeIds() const {
    return shapeIds;
}

void Plane::BoundaryCheck(const Vector3D& pos, double diameter) const
{
    const PlaneAxes& axes = STANDARD_PLANES[static_cast<int>(direction)];

    const Vector3D d { pos.x - position.x, pos.y - position.y, pos.z - position.z };

    const double u = Dot(d, axes.right);
    const double v = Dot(d, axes.up);

    const double limit = size / 2 + EPSILON;
    if (std::abs(u) + diameter / 2 > limit || std::abs(v) + diameter / 2 > limit) {
        throw EngineException(ErrorCode::OutOfBounds, "Position is out of plane bounds");
    }
}

bool Plane::IsContain(unsigned int id)
{
    if (shapeIds.find(id) == shapeIds.end()) {
        return false;
    }
    else {
        return true;
    }
}
