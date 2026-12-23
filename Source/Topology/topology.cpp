#include "topology.hpp"


Topology::Topology(std::vector<Face> faces) : faces(faces) {}

std::vector<Face> Topology::GetFaces() const {
    return faces;
}

void Topology::AddFace(const Face& face) {
    faces.push_back(face);
}

