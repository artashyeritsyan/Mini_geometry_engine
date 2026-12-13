#ifndef POINT_HPP
#define POINT_HPP

#include "vector.hpp"
#include "shape.hpp"

class Point : public Shape {
public:
    Point(ObjectId id, const Vector3D& position);

    double DistanceTo(const Point& target) const;

    const Vector3D& GetPosition() const;
    void SetPosition(const Vector3D& pos);

private:
    Vector3D position;
};

#endif // POINT_HPP
