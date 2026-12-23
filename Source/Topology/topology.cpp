#include "topology.hpp"


Topology::Topology(const std::vector<Face>& faces) : faces(faces) {}

const std::vector<Face>& Topology::GetFaces() const {
    return faces;
}

void Topology::AddFace(const Face& face) {
    faces.push_back(face);
}

