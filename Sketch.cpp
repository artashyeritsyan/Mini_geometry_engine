#include "Sketch.hpp"

#include <memory>

#include "Exception/exception.hpp"
#include "Models/circle.hpp"
#include "Models/line.hpp"
#include "Models/point.hpp"


void Sketch::CreatePlane(Vector3D position, Direction direction, double size)
{
    if (planes.find(currentPlaneId) != planes.end()) {
        Plane plane{position, direction, size};
        planes.emplace(direction, Plane (position, direction, size));

        return;
    }else {
        /// TODO: Add prints/exception or message for client that the plane already created        
    }
    /// TODO: check if the plane with the same Direction is exists than do not create a new one. DONE

}

void Sketch::RemovePlane()
{
    if(planes.find(currentPlaneId) != planes.end()) {
        planes[currentPlaneId].RemoveAllShapes();
        planes.erase(currentPlaneId);
    }


    /// TODO: add some print that the plane removed successfully 
}

void Sketch::CreatePoint(Vector3D position)
{
    if(planes.find(currentPlaneId) != planes.end()) {
        auto point = std::make_unique<Point>(position);
        planes[currentPlaneId].AddShape(std::move(point));
    }
}

void Sketch::CreateLine(Vector3D pos1, Vector3D pos2)
{
    if(planes.find(currentPlaneId) != planes.end()) {
        auto line = std::make_unique<Line>(pos1, pos2);
        planes[currentPlaneId].AddShape(std::move(line));
    }
}

void Sketch::CreateCircle(Vector3D position, double radious)
{
    if(planes.find(currentPlaneId) != planes.end()) {
        auto circle = std::make_unique<Circle>(radious, position);
        planes[currentPlaneId].AddShape(std::move(circle));
    }

}

Plane &Sketch::GetCurrentPlane()
{
    if(planes.find(currentPlaneId) == planes.end()) {
        throw EngineException("Current plane does not exist");
    }

    return planes[currentPlaneId];
}
