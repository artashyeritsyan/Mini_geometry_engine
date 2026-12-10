#ifndef SKETCH_HPP
#define SKETCH_HPP

#include "Models/plane.hpp"

#include <unordered_map>

// TODO: Make the Sketch Singleton, to get its instance from each part.
// Or add the Sketch as a parameter of Action.

class Sketch {
public:
    void CreatePlane(Vector3D position, Direction direction, double size);// todo const &
    void RemovePlane();

    void CreatePoint(Vector3D position);
    void CreateLine(Vector3D pos1, Vector3D pos2);
    void CreateCircle(Vector3D position, double radious);

    Plane& GetCurrentPlane();

private:
    std::unordered_map<Direction, Plane> planes;
    Direction currentPlaneId;
};

#endif // SKETCH_HPP