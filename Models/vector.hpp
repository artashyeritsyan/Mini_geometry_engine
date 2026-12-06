#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <iostream>
#include <math.h>

// #include "../Exception/exception.hpp"

constexpr double EPSILON = 1e-9;

class Vector3D {

public:
    Vector3D(double a_x = 0, double a_y = 0, double a_z = 0) : x(a_x), y(a_y), z(a_z) {}
    Vector3D(const Vector3D& other) : x(other.x), y(other.y), z(other.z) {}

    double Length();

    Vector3D Normalize();

    Vector3D operator+(const Vector3D& other) const;
    Vector3D operator-(const Vector3D& other) const;
    Vector3D operator=(const Vector3D& other);

// private:
    double x;
    double y;
    double z;
};


#endif // VECTOR_HPP