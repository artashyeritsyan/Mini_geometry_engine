#ifndef PART_HPP
#define PART_HPP

#include "Models/object.hpp"
#include "Models/plane.hpp"
#include "Models/shape.hpp"

#include <map>
#include <memory>

class Part {
public:
    ObjectId CreatePlane(const Vector3D& position, Direction direction, double size);
    void SelectPlane(ObjectId id);

    ObjectId CreatePoint(const Vector3D& position);
    ObjectId CreateLine(const Vector3D& start, const Vector3D& end);
    ObjectId CreateCircle(const Vector3D& position, double diameter);

    void Remove(ObjectId id);

    Object& GetObject(ObjectId id);
    ObjectType GetType(ObjectId id);
    Plane& GetPlane(ObjectId id);
    Shape& GetShape(ObjectId id);
    Plane& GetCurrentPlane();

private:
    std::map<ObjectId, std::unique_ptr<Object>> objects;

    ObjectId nextId = 1;
    ObjectId currentPlaneId = 0;
};

#endif // PART_HPP
