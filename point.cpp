#include "point.hpp"

double Point::DistanceTo(Point target) {        
    return (target.position - position).Length();
}

const Vector3D& Point::GetPosition() const {
    return position;
}

void Point::SetPosition(const Vector3D& pos) {
    ValidatePoint();
    position = pos; // Handle this part
}