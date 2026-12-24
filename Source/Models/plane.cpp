#include "Models/plane.hpp"
#include "Exception/exception.hpp"

#include <cmath>
#include <iterator>
#include <string>

Plane::Plane(unsigned int id, const Vector3D& position, PlaneDirection direction, double size)
        : Object(id, ObjectType::Plane), position(position), direction(direction), size(size)
{
    if (static_cast<std::size_t>(direction) >= std::size(STANDARD_PLANES)) {
        throw EngineException(ErrorCode::InvalidGeometry, "Invalid plane direction");
    }
    position.ValidateFinite();

    if (!(size > 1.0)) {
        throw EngineException(ErrorCode::InvalidGeometry, "Plane size must be greater than 1");
    }
    if (size > MAX_PLANE_SIZE) {
        throw EngineException(ErrorCode::InvalidGeometry,
            "Plane size cannot be greater than " + std::to_string(MAX_PLANE_SIZE));
    }
}

const Vector3D& Plane::GetNormal() const {
    return STANDARD_PLANES[static_cast<int>(direction)].normal;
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

void Plane::BoundaryCheck(const Vector3D& pos, double radius) const
{
    const PlaneAxes& axes = STANDARD_PLANES[static_cast<int>(direction)];

    const Vector3D d = pos - position;
    d.ValidateFinite();
    
    if (!std::isfinite(radius) || radius < 0) {
        throw EngineException(ErrorCode::InvalidGeometry, "Boundary radius must be finite and nonnegative");
    }
    
    if (std::abs(d.Dot(axes.normal)) > EPSILON) {
        throw EngineException(ErrorCode::OutsideActivePlane, "Position must lie on the active plane");
    }

    const double u = d.Dot(axes.right);
    const double v = d.Dot(axes.up);
    const double limit = size / 2 + EPSILON;

    if (std::abs(u) + radius > limit || std::abs(v) + radius > limit) {
        throw EngineException(ErrorCode::OutOfBounds, "Position is out of plane bounds");
    }
}

void Plane::ValidateLine(const Vector3D& start, const Vector3D& end) const
{
    BoundaryCheck(start);
    BoundaryCheck(end);

    const PlaneAxes& axes = STANDARD_PLANES[static_cast<int>(direction)];
    const Vector3D delta = end - start;

    const double u = delta.Dot(axes.right);
    const double v = delta.Dot(axes.up);

    if (std::sqrt(u * u + v * v) < EPSILON) {
        throw EngineException(ErrorCode::InvalidGeometry, "Line is too short on the plane");
    }
}

void Plane::CheckShape(unsigned int id) const
{
    if (!ContainsShape(id)) {
        throw EngineException(ErrorCode::OutsideActivePlane, "Object is not in the active plane");
    }
}

bool Plane::ContainsShape(unsigned int id) const
{
    return shapeIds.find(id) != shapeIds.end();
}
