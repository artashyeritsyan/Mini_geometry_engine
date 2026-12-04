#include "point.hpp"


Point::Point (double a_x = 0, double a_y = 0, double a_z = 0) : Shape(ShapeType::Point_e), position(a_x, a_y, a_z) {
    std::cout << "x = " << position.x << " y = " << position.y << " z = " << position.z << std::endl;
    ValidatePoint();
}

Point::Point (const Vector3D& a_position) : Shape(ShapeType::Point_e), position(a_position) {ValidatePoint();}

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

void Point::ValidatePoint() {
    if (std::abs(position.x) >= EPSILON && std::abs(position.y) >= EPSILON && std::abs(position.z) >= EPSILON) {
        throw EngineException("At least 1 coordinate needs to be 0");
    }
}