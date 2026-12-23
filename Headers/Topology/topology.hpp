#ifndef TOPOLOGY_HPP
#define TOPOLOGY_HPP

#include "face.hpp"

// In future the Topology can have an interface keep generic parts of different types of objects
class Topology {
public:
    Topology(std::vector<Face> faces);

    std::vector<Face> GetFaces() const;
    void AddFace(const Face& face);
private:
    std::vector<Face> faces;
};


#endif // TOPOLOGY_HPP