#include "point.hpp"


Point::Point (double a_x, double a_y, double a_z) : Shape(ShapeType::Point_e), position(a_x, a_y, a_z) {
    std::cout << "x = " << position.x << " y = " << position.y << " z = " << position.z << std::endl;
    ValidatePoint(position);
}

Point::Point (const Vector3D& a_position) : Shape(ShapeType::Point_e), position(a_position) {ValidatePoint(a_position);}

double Point::DistanceTo(Point target) {        
    return (target.position - position).Length();
}

const Vector3D& Point::GetPosition() const {
    return position;
}

void Point::SetPosition(const Vector3D& pos) {
    ValidatePoint(pos);
    position = pos; // Handle this part
}

void Point::ValidatePoint(const Vector3D& pos) {
    if (std::abs(pos.x) >= EPSILON && std::abs(pos.y) >= EPSILON && std::abs(pos.z) >= EPSILON) {
        throw EngineException("At least 1 coordinate needs to be 0");
    }
}