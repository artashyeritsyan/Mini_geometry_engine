#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "../Enums/shapeType.hpp"
// #include "vector.hpp"

// SHAPE or GEOMETRY

enum class ObjectType {
    Plane,
    Point,
    Line,
    Circle,

    Count
};

class Shape {
public:
    Shape (ShapeType tp);

    const ShapeType& GetType();
    void SetType(const ShapeType& tp);

    virtual ~Shape() = 0;

private:
    ShapeType type;
};


#endif // SHAPE_HPP