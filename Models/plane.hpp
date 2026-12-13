#ifndef PLANE_HPP
#define PLANE_HPP

#include <set>

#include "object.hpp"
#include "vector.hpp"

#include "../Enums/directions.hpp"

struct PlaneAxes {
    Vector3D right;
    Vector3D up;
    Vector3D normal;
};

const PlaneAxes STANDARD_PLANES[6] = {
    { { 1, 0, 0 }, { 0, 1, 0 }, {  0, 0,  1 } },
    { {-1, 0, 0 }, { 0, 1, 0 }, {  0, 0, -1 } },
    { { 0, 0,-1 }, { 0, 1, 0 }, {  1, 0,  0 } },
    { { 0, 0, 1 }, { 0, 1, 0 }, { -1, 0,  0 } },
    { { 1, 0, 0 }, { 0, 0,-1 }, {  0, 1,  0 } },
    { { 1, 0, 0 }, { 0, 0, 1 }, {  0,-1,  0 } },
};

class Plane : public Object {
public:
    Plane(ObjectId id, const Vector3D& position, Direction direction, double size);

    void AddShape(ObjectId shapeId);
    void RemoveShape(ObjectId shapeId);
    const std::set<ObjectId>& GetShapeIds() const;

private:
    Vector3D position;
    Direction direction;
    double size = 100;

    std::set<ObjectId> shapeIds;
};

#endif // PLANE_HPP
