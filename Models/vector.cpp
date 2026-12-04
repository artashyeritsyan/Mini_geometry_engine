#include "vector.hpp"

double Vector3D::Length() {
    return sqrt(x*x + y*y + z*z);
}

Vector3D Vector3D::Normalize() {
    double len = Length();

    if (std::abs(len) < EPSILON) {
        throw MyException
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
    x = other.x;
    y = other.y;
    z = other.z;

    return *this;
}