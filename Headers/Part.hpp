#ifndef PART_HPP
#define PART_HPP

#include "Models/object.hpp"
#include "Models/plane.hpp"
#include "Models/shape.hpp"

#include <map>
#include <memory>
#include <vector>

class Part {
public:
    unsigned int CreatePlane(const Vector3D& position, Direction direction, double size);

    unsigned int CreatePoint(const Vector3D& position);
    unsigned int CreateLine(const Vector3D& start, const Vector3D& end);
    unsigned int CreateCircle(const Vector3D& position, double diameter);
    
    unsigned int UpdatePoint(unsigned int id, const Vector3D& newPosition);
    unsigned int UpdateLine(unsigned int id, const Vector3D& start, const Vector3D& end);
    unsigned int UpdateCircle(unsigned int id, const Vector3D& position, double diameter);
    
    // unsigned int UpdateObject(unsigned int id, )

    unsigned int DeactivatePlane();
    unsigned int ActivatePlane(unsigned int id);

    void Remove(unsigned int id);

    Object& GetObject(unsigned int id);
    ObjectType GetType(unsigned int id);
    Plane& GetPlane(unsigned int id);
    Shape& GetShape(unsigned int id);
    Plane& GetActivePlane();

private:
    std::map<unsigned int, std::unique_ptr<Object>> objects;

    std::vector<unsigned int> planes;

    unsigned int nextId = 1;
    unsigned int activePlaneId = 0;  // If it 0 it means that nothing is Active
};

#endif // PART_HPP
