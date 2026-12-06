#ifndef PLANE_HPP
#define PLANE_HPP

#include <memory>
#include <vector>

#include "circle.hpp"
#include "line.hpp"
#include "shape.hpp"

class Plane {
    // Plane (Vector)
    
    Plane(const Point& position, const Vector3D& direction, double size)
        : position(position), direction(direction), size(size) {}

    void AddShape(std::unique_ptr<Shape> shape) {
        shapes.push_back(std::move(shape));
    }

private:
    Point position;
    Vector3D direction;

    // the plane will be square
    double size;

    // think about making it map.
    std::vector<std::unique_ptr<Shape>> shapes;

    std::vector<Vector3D> planeDirections; // Not finished yet
};

#endif // PLANE_HPP