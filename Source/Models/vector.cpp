#include "Models/vector.hpp"

#include <cmath>

#include "Exception/exception.hpp"

Vector3D::Vector3D(double a_x, double a_y, double a_z) : x(a_x), y(a_y), z(a_z) {}

void Vector3D::ValidateFinite() const
{
    if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) {
        throw EngineException(ErrorCode::InvalidGeometry, "Coordinates must be finite");
    }
}

double Vector3D::Length() const
{
    return std::sqrt(Dot(*this));
}

double Vector3D::Dot(const Vector3D& other) const {
    return x * other.x + y * other.y + z * other.z;
}

Vector3D Vector3D::Normalized() const {
    double len = Length();

    if (len < EPSILON) {
        throw EngineException(ErrorCode::InvalidGeometry, "Cannot normalize a zero vector");
    }

    return Vector3D(x/len, y/len, z/len);
}

Vector3D Vector3D::operator+(const Vector3D& other) const {
    return Vector3D(x + other.x, y + other.y, z + other.z);
}

Vector3D Vector3D::operator-(const Vector3D& other) const {
    return Vector3D(x - other.x, y - other.y, z - other.z);
}
