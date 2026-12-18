#include "Models/circle.hpp"

#include "Exception/exception.hpp"

Circle::Circle(unsigned int id, const Vector3D& center, double diameter) : Shape(id, ObjectType::Circle), center(center), diameter(diameter)
{
    ValidateDiameter(diameter);
}

void Circle::ValidateDiameter(double diameter) {
    if (!(diameter >= EPSILON)) {
        throw EngineException(ErrorCode::InvalidGeometry, "Circle diameter must be greater than 0");
    }
}

double Circle::GetDiameter() const {
    return diameter;
}

void Circle::SetDiameter(double new_diameter) {
    ValidateDiameter(new_diameter);
    diameter = new_diameter;
}

const Vector3D& Circle::GetPosition() const {
    return center;
}

void Circle::SetPosition(const Vector3D& position) {

    center = position;
}
