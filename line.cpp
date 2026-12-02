#include "line.hpp"

double Line::Length() {
    return start.DistanceTo(end);
}

Vector3D Line::Direction() {
    return end.GetPosition() - start.GetPosition();
}