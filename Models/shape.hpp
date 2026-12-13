#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "object.hpp"

class Shape : public Object {
public:
    Shape(ObjectId id, ObjectType type) : Object(id, type) {}
    virtual ~Shape() = 0;
};

#endif // SHAPE_HPP
