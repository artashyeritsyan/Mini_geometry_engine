#include "Models/line.hpp"

Line::Line(unsigned int id, const Vector3D& start, const Vector3D& end) : Shape(id, ObjectType::Line), start(start), end(end) {}

double Line::Length() const {
    return (end - start).Length();
}

Vector3D Line::Direction() const {
    return end - start;
}
