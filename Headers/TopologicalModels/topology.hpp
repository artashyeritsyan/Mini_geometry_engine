#ifndef TOPOLOGY_HPP
#define TOPOLOGY_HPP

#include <vector>

#include "topologyEnum.hpp"

class Vertex;
class Edge;


class Face {
public:
    Face(FaceType faceType, std::vector<Edge> edges);

    FaceType GetFaceType() const {}

    std::vector<Edge> GetEdges() const;
    void AddEdge(const Edge& edge);
private:
    FaceType type;
    std::vector<Edge> edges;
};

class Topology {
public:
    std::vector<Face> GetFaces() const;
    void AddFace(const Face& face);
private:
    std::vector<Face> faces;
};


#endif // TOPOLOGY_HPP