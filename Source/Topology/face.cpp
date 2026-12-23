#include "face.hpp"


Face::Face(FaceType faceType, std::vector<Edge> edges) : type(faceType), edges(edges) {}

FaceType Face::GetFaceType() const {
    return type;
}

std::vector<Edge> Face::GetEdges() const {
    return edges;
}

void Face::AddEdge(const Edge& edge) {
    edges.push_back(edge);
}
