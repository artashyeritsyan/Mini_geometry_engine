#include "shape.hpp"

const ShapeType& Shape::GetType() {
    return type;
} 

// it is alsoe can be removed
void Shape::SetType(const ShapeType& tp) {
    type = tp;
}