#ifndef POINT_HPP
#define POINT_HPP

#include "vector.hpp"
#include "../Exception/exception.hpp"
#include "shape.hpp"

class Point : public Shape {
public:
    explicit Point (double a_x = 0, double a_y = 0, double a_z = 0);
    Point (const Vector3D& a_position);

    double DistanceTo(Point target);

    const Vector3D& GetPosition() const;
    void SetPosition(const Vector3D& pos);

private:
    void ValidatePoint(const Vector3D& pos);

private:
    Vector3D position;
};



#endif // POINT_HPP