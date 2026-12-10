#ifndef PLANE_HPP
#define PLANE_HPP

#include <memory>
#include <vector>

#include "circle.hpp"
#include "line.hpp"
#include "shape.hpp"

#include "../Enums/directions.hpp"

struct PlaneAxes {
    Vector3D right;
    Vector3D up;
    Vector3D normal;
};

// This version or make it map
const PlaneAxes STANDARD_PLANES[6] = {
    { { 1, 0, 0 }, { 0, 1, 0 }, {  0, 0,  1 } }, // Front
    { {-1, 0, 0 }, { 0, 1, 0 }, {  0, 0, -1 } }, // Back
    { { 0, 0,-1 }, { 0, 1, 0 }, {  1, 0,  0 } }, // Right
    { { 0, 0, 1 }, { 0, 1, 0 }, { -1, 0,  0 } }, // Left
    { { 1, 0, 0 }, { 0, 0,-1 }, {  0, 1,  0 } }, // Top
    { { 1, 0, 0 }, { 0, 0, 1 }, {  0,-1,  0 } }, // Bottom
};

class Plane {
public:
    Plane(const Point& position, const Direction& direction, double size);
    Plane() = default;

    void AddShape(std::unique_ptr<Shape> shape);
    void RemoveAllShapes();

private:
    Point position;
    Direction direction;
    // Vector3D direction;

    // the plane will be square
    double size = 100;

    // think about making it map.
    std::vector<std::unique_ptr<Shape>> shapes;

};

#endif // PLANE_HPP