#include "Models/vector.hpp"

#include <cmath>

#include "Exception/exception.hpp"

double Vector3D::Length() const {
    return std::sqrt(x*x + y*y + z*z);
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
