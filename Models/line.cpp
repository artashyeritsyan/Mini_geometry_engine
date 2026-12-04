#include "line.hpp"

Line::Line(Point startPoint, Point endPoint) : Shape(ShapeType::Line_e), start(startPoint), end(endPoint)  {}

double Line::Length() {
    return start.DistanceTo(end);
}

Vector3D Line::Direction() {
    return end.GetPosition() - start.GetPosition();
}