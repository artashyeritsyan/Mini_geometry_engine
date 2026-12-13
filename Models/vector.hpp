#ifndef VECTOR_HPP
#define VECTOR_HPP

constexpr double EPSILON = 1e-9;

class Vector3D {

public:
    Vector3D(double a_x = 0, double a_y = 0, double a_z = 0) : x(a_x), y(a_y), z(a_z) {}

    double Length() const;

    Vector3D Normalized() const;

    Vector3D operator+(const Vector3D& other) const;
    Vector3D operator-(const Vector3D& other) const;

    double x;
    double y;
    double z;
};


#endif // VECTOR_HPP