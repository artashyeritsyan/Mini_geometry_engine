#ifndef VERTEX_HPP
#define VERTEX_HPP

#include <vector>

#include "topologyEnum.hpp"
#include "../Models/vector.hpp"

class Vertex {
public:
    Vertex(Vector3D pos);

    const Vector3D& GetPosition() const;
private:
    Vector3D position;
};


#endif // VERTEX_HPP