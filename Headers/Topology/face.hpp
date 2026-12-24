#ifndef FACE_HPP
#define FACE_HPP

#include "edge.hpp"

class Face {
public:
    Face(FaceType faceType, const std::vector<Edge>& edges);

    FaceType GetFaceType() const;

    const std::vector<Edge>& GetEdges() const;
    void AddEdge(const Edge& edge);
private:
    std::vector<Edge> edges;
    FaceType type;
};


#endif // FACE_HPP