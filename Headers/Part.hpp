#ifndef PART_HPP
#define PART_HPP

#include <map>
#include <memory>
#include <vector>

#include "Models/object.hpp"
#include "Models/plane.hpp"
#include "Models/shape.hpp"
#include "Topology/topology.hpp"

class Part {
public:
    unsigned int CreatePlane(const Vector3D& position, PlaneDirection direction, double size);

    unsigned int CreatePoint(const Vector3D& position);
    unsigned int CreateLine(const Vector3D& start, const Vector3D& end);
    unsigned int CreateCircle(const Vector3D& position, double radius);

    unsigned int UpdatePoint(unsigned int id, const Vector3D& newPosition);
    unsigned int UpdateLine(unsigned int id, const Vector3D& start, const Vector3D& end);
    unsigned int UpdateCircle(unsigned int id, const Vector3D& position, double radius);

    unsigned int DeactivatePlane();
    unsigned int ActivatePlane(unsigned int id);

    void Remove(unsigned int id);
    void Remove(const std::vector<unsigned int>& ids);

    /// TODO: THey should return a Topology to client 
    void Extrude(const std::vector<unsigned int>& ids, double height, ExtrudeDirection direction);
    
    const Object& GetObject(unsigned int id) const;
    ObjectType GetType(unsigned int id) const;
    Plane& GetPlane(unsigned int id = 0);
    const Shape& GetShape(unsigned int id) const;
    
private:
    Topology ExtrudeCircle(unsigned int id, double height, ExtrudeDirection direction);
    Topology ExtrudePolygon(const std::vector<unsigned int>& ids, double height, ExtrudeDirection direction);

    Object* GetObjectPtr(unsigned int id) const;
    unsigned int ActivePlaneId() const;

    unsigned int RegisterObject(std::unique_ptr<Object> object, Plane* plane = nullptr);

    std::map<unsigned int, std::unique_ptr<Object>> objects;
    unsigned int nextId = 1;
    unsigned int activePlaneId = 0;  // If it 0 it means that nothing is Active
};

#endif // PART_HPP
