#ifndef PLANE_HPP
#define PLANE_HPP

#include <set>

#include "Models/object.hpp"
#include "Models/vector.hpp"

#include "Enums/directions.hpp"

const int MAX_PLANE_SIZE = 10000;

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
    Plane(unsigned int id, const Vector3D& position, PlaneDirection direction, double size);

    const Vector3D& GetNormal() const;
    void AddShape(unsigned int shapeId);
    void RemoveShape(unsigned int shapeId);
    void CheckShape(unsigned int id) const;
    bool ContainsShape(unsigned int id) const;
    const std::set<unsigned int>& GetShapeIds() const;

    void BoundaryCheck(const Vector3D& pos, double radius = 0) const;
    void ValidateLine(const Vector3D& start, const Vector3D& end) const;

private:
    Vector3D position;
    PlaneDirection direction;
    double size;

    std::set<unsigned int> shapeIds;
};

#endif // PLANE_HPP
