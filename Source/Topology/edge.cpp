#include "edge.hpp"

Edge::Edge(const std::variant<LineData, CircleData>& geometry, const std::vector<Vertex>& vertices)
    : vertices(vertices), geometry(geometry) {}

EdgeType Edge::GetEdgeType() const {
    return std::holds_alternative<LineData>(geometry) ? EdgeType::LineEdge : EdgeType::CircleEdge;
}

const Vector3D& Edge::GetPosition() const {
    if (const auto* line = std::get_if<LineData>(&geometry)) {
        return line->start;
    }
    return std::get<CircleData>(geometry).center;
}

const std::variant<Edge::LineData, Edge::CircleData>& Edge::GetGeometry() const {
    return geometry;
}

const std::vector<Vertex>& Edge::GetVertices() const {
    return vertices;
}

void Edge::AddVertex(const Vertex& vertex) {
    vertices.push_back(vertex);
}