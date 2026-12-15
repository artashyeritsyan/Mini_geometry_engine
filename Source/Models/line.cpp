#include "Models/line.hpp"
#include "Exception/exception.hpp"

Line::Line(unsigned int id, const Vector3D& start, const Vector3D& end) : Shape(id, ObjectType::Line) {
    
    if (start.x == end.x && start.y == end.y && start.z == end.z) {
        throw EngineException("Line start and end points cannot be the same");
    }
    
    this->start = start;
    this->end = end;
}

double Line::Length() const {
    return (end - start).Length();
}

Vector3D Line::Direction() const {
    return end - start;
}
