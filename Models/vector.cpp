#include "vector.hpp"

#include <cmath>

double Vector3D::Length() {
    return std::sqrt(x*x + y*y + z*z);
}

Vector3D Vector3D::Normalize() {
    double len = Length();

    // It means that the vector is (0, 0, 0);
    if (std::abs(len) < EPSILON) {
        return Vector3D(0, 0, 0);
    }

    return Vector3D(x/len, y/len, z/len);
}

Vector3D Vector3D::operator+(const Vector3D& other) const {
    return Vector3D(x + other.x, y + other.y, z + other.z);
}

Vector3D Vector3D::operator-(const Vector3D& other) const {
    return Vector3D(x - other.x, y - other.y, z - other.z);
}

Vector3D Vector3D::operator=(const Vector3D& other) {
    if (this == &other) {
        return *this;
    }

    x = other.x;
    y = other.y;
    z = other.z;

    return *this;
}