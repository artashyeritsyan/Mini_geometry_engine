#include "Models/point.hpp"

#include <cmath>

namespace {

bool ValidatePoint(const Vector3D& pos) {
    if (std::abs(pos.x) >= EPSILON && std::abs(pos.y) >= EPSILON && std::abs(pos.z) >= EPSILON) {
        return false;
    }
    return true;
}

} // unnamed namespace

Point::Point(unsigned int id, const Vector3D& position) : Shape(id, ObjectType::Point), position(position) {}

double Point::DistanceTo(const Point& target) const {
    return (target.position - position).Length();
}

const Vector3D& Point::GetPosition() const {
    return position;
}

void Point::SetPosition(const Vector3D& pos) {
    if (ValidatePoint(pos)) {
        position = pos;
    }
}
