#include "shape.hpp"


Shape::Shape (ShapeType tp) : type(tp) {}

Shape::~Shape() = default;

const ShapeType& Shape::GetType() {
    return type;
} 

// it is alsoe can be removed
void Shape::SetType(const ShapeType& tp) {
    type = tp;
}