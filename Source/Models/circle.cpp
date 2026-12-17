#include "Models/circle.hpp"

#include "Exception/exception.hpp"

Circle::Circle(unsigned int id, const Vector3D& center, double diameter) : Shape(id, ObjectType::Circle), center(center), diameter(diameter)
{
    CheckDiameterValidity(diameter);
}

bool Circle::CheckDiameterValidity(double diameter) {
    if (diameter <= 0) {
        throw EngineException(ErrorCode::InvalidGeometry, "Circle diameter must be greater than 0");
    }

    return true;
}

double Circle::GetDiameter() const {
    return diameter;
}

void Circle::SetDiameter(double new_diameter) {
    if (CheckDiameterValidity(new_diameter)) {
        diameter = new_diameter;
    }
}

const Vector3D& Circle::GetPosition() const {
    return center;
}

void Circle::SetPosition(const Vector3D& position) {

    center = position;
}
