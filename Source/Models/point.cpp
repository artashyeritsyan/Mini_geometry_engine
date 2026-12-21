#include "Models/point.hpp"

Point::Point(unsigned int id, const Vector3D& position) : Shape(id, ObjectType::Point), position(position) {
    position.ValidateFinite();
}

double Point::DistanceTo(const Point& target) const {
    return (target.position - position).Length();
}

const Vector3D& Point::GetPosition() const {
    return position;
}

void Point::SetPosition(const Vector3D& pos) {
    pos.ValidateFinite();
    position = pos;
}
