#ifndef EDGE_HPP
#define EDGE_HPP

#include "vertex.hpp"


class Edge {
public:
    Edge(EdgeType edgeType, std::vector<Vertex> vertices);

    EdgeType GetEdgeType() const;

    std::vector<Vertex> GetVertices() const;
    void AddVertex(const Vertex& vertex);
private:
    EdgeType type;
    std::vector<Vertex> vertices;
};


#endif // EDGE_HPP