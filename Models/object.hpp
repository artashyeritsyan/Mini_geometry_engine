#ifndef OBJECT_HPP
#define OBJECT_HPP

#include <cstddef>

using ObjectId = std::size_t;

enum class ObjectType {
    Plane,
    Point,
    Line,
    Circle,

    Count
};

class Object {
public:
    Object(ObjectId id, ObjectType type) : id(id), type(type) {}
    virtual ~Object() = default;

    ObjectId GetId() const { return id; }
    ObjectType GetType() const { return type; }

private:
    ObjectId id;
    ObjectType type;
};

#endif // OBJECT_HPP
