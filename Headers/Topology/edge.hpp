#ifndef EDGE_HPP
#define EDGE_HPP

#include <variant>

#include "vertex.hpp"
#include "Models/vector.hpp"


class Edge {
public:
    struct LineData {
        Vector3D start;
        Vector3D end;
    };

    struct CircleData {
        Vector3D center;
        double radius;
    };

    Edge(const std::variant<LineData, CircleData>& geometry, const std::vector<Vertex>& vertices);

    EdgeType GetEdgeType() const;
    const Vector3D& GetPosition() const;
    const std::variant<LineData, CircleData>& GetGeometry() const;

    const std::vector<Vertex>& GetVertices() const;
    void AddVertex(const Vertex& vertex);
private:
    std::vector<Vertex> vertices;
    std::variant<LineData, CircleData> geometry;
};


#endif // EDGE_HPP