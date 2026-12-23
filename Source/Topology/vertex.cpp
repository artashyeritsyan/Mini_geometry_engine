#include "vertex.hpp"

Vertex::Vertex(Vector3D pos) : position(pos) {}

const Vector3D &Vertex::GetPosition() const
{
    return position;
}

