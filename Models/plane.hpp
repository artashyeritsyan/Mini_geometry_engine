#ifndef PLANE_HPP
#define PLANE_HPP

#include <vector>

#include "circle.hpp"
#include "line.hpp"
#include "shape.hpp"

class Plane {
    // Plane (Vector)

    void AddShape(Shape shape) {
        shapes.push_back(shape);
    }

private:
    Point position;
    Vector3D direction;

    // the plane will be square
    double size;

    // think about making it map.
    std::vector<Shape> shapes;

    std::vector<Vector3D> planeDirections; // Not finished yet
};

#endif // PLANE_HPP