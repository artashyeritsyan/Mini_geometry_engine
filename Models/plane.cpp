#include "plane.hpp"

Plane::Plane(const Point& position, const Direction& direction, double size)
        : position(position), direction(direction), size(size) {
            
        }

void Plane::AddShape(std::unique_ptr<Shape> shape) {
        shapes.push_back(std::move(shape));
    }

void Plane::RemoveAllShapes()
{
    for (auto& shape : shapes) {
        shape.reset();
    }

    shapes.clear();
}