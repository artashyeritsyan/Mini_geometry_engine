#include "face.hpp"


Face::Face(FaceType faceType, const std::vector<Edge>& edges) : edges(edges), type(faceType) {}

FaceType Face::GetFaceType() const {
    return type;
}

const std::vector<Edge>& Face::GetEdges() const {
    return edges;
}

void Face::AddEdge(const Edge& edge) {
    edges.push_back(edge);
}
