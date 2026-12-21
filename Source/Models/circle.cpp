#include "Models/circle.hpp"

#include "Exception/exception.hpp"

#include <cmath>
#include <sstream>

Circle::Circle(unsigned int id, const Vector3D& center, double radius) : Shape(id, ObjectType::Circle), center(center), radius(radius)
{
    ValidateRadius(radius);
    center.ValidateFinite();
}

void Circle::ValidateRadius(double radius) {
    if (!std::isfinite(radius) || radius < EPSILON) {
        std::ostringstream message;
        message << "Circle radius must be finite and at least " << EPSILON;
        throw EngineException(ErrorCode::InvalidGeometry, message.str());
    }
}

double Circle::GetRadius() const {
    return radius;
}

void Circle::SetRadius(double new_radius) {
    ValidateRadius(new_radius);
    radius = new_radius;
}

const Vector3D& Circle::GetPosition() const {
    return center;
}

void Circle::SetPosition(const Vector3D& position) {
    position.ValidateFinite();
    center = position;
}
