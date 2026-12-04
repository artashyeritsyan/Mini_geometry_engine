#ifndef POINT_HPP
#define POINT_HPP

#include "vector.hpp"
#include "exception.hpp"
#include "shape.hpp"

class Point : Shape {
public:
    Point (double a_x, double a_y, double a_z);
    Point (const Vector3D& a_position);

    double DistanceTo(Point target);

    const Vector3D& GetPosition() const;
    void SetPosition(const Vector3D& pos);

    void ValidatePoint();

private:
    Vector3D position;
};



#endif // POINT_HPP