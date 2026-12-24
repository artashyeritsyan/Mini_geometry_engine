#ifndef EDGE_HPP
#define EDGE_HPP

#include "vertex.hpp"


class Edge {
public:
    Edge(EdgeType edgeType, const std::vector<Vertex>& vertices);

    EdgeType GetEdgeType() const;

    const std::vector<Vertex>& GetVertices() const;
    void AddVertex(const Vertex& vertex);
private:
    std::vector<Vertex> vertices;
    /// TODO: Add circle parameters here, center and radius. Or add circle without id
    /// TODO: The same for Line, add line parameters or Line member to hold start and end points
    EdgeType type;
};


#endif // EDGE_HPP