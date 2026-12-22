#ifndef VECTOR_HPP
#define VECTOR_HPP

constexpr double EPSILON = 1e-9;

class Vector3D {

public:
    Vector3D(double a_x, double a_y, double a_z);

    void ValidateFinite() const;
    double Length() const;
    double Dot(const Vector3D& other) const;

    Vector3D Normalized() const;

    Vector3D operator+(const Vector3D& other) const;
    Vector3D operator-(const Vector3D& other) const;

    double x;
    double y;
    double z;
};


#endif // VECTOR_HPP
