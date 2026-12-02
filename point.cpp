#include "point.hpp"

double Point::DistanceTo(Point target) {        
    return (target.position - position).Length();
}

const Vector3D& Point::GetPosition() const {
    return position;
}

void Point::SetPosition(Vector3D& pos) {
    position = pos; // Handle this part
    ValidatePoint();
}