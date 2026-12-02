#ifndef POINT_HPP
#define POINT_HPP

#include "vector.hpp"
#include "exception.hpp"

class Point {
public:
    Point (double a_x = 0, double a_y = 0, double a_z = 0) : position(a_x, a_y, a_z) {
        std::cout << "x = " << position.x << " y = " << position.y << " z = " << position.z << std::endl;
        ValidatePoint();
    }
    Point (const Vector3D& a_position) : position(a_position) {ValidatePoint();}

    double DistanceTo(Point target);

    const Vector3D& GetPosition() const;
    void SetPosition(const Vector3D& pos);

    // TODO: add exception that at least one coordinate needs to be 0.
    void ValidatePoint() {
        if (position.x != 0 && position.y != 0 && position.z != 0) {
            throw MyException("At least 1 coordinate needs to be 0");
        }
    }

private:
    Vector3D position;
};



#endif // POINT_HPP