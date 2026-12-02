#ifndef POINT_HPP
#define POINT_HPP

#include "vector.hpp"

class Point {
public:
    Point (double a_x = 0, double a_y = 0, double a_z = 0) : position(a_x, a_y, a_z) {}
    Point (const Vector3D& a_position) : position(a_position) {}

    double DistanceTo(Point target);

    const Vector3D& GetPosition() const;
    void SetPosition(Vector3D& pos);

    // TODO: add exception that at least one coordinate needs to be 0.

private:
    Vector3D position;
};



#endif // POINT_HPP