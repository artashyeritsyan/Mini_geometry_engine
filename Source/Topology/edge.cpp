#include "edge.hpp"

Edge::Edge(EdgeType edgeType, std::vector<Vertex> vertices) : type(edgeType) {}

EdgeType Edge::GetEdgeType() const {
    return type;
}

std::vector<Vertex> Edge::GetVertices() const {
    return vertices;
}

void Edge::AddVertex(const Vertex& vertex) {
    vertices.push_back(vertex);
}