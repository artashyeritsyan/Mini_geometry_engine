#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "../Enums/shapeType.hpp"
// #include "vector.hpp"

// SHAPE or GEOMETRY

class Shape {
public:
    Shape (ShapeType tp);

    const ShapeType& GetType();
    void SetType(const ShapeType& tp);

    virtual ~Shape() = 0;

private:
    // static std::size_t id; // Think about removing it
    ShapeType type;
};


#endif // SHAPE_HPP