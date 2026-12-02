#include "line.hpp"

double Line::Length() {
    return start.DistanceTo(end);
}