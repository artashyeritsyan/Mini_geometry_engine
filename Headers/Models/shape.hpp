#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "Models/object.hpp"

class Shape : public Object {
public:
    Shape(unsigned int id, ObjectType type) : Object(id, type) {}
    virtual ~Shape() = 0;
};

#endif // SHAPE_HPP
