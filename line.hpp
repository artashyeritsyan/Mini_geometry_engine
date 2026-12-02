#ifndef LINE_HPP
#define LINE_HPP

#include "point.hpp"

class Line { 

public:
    Line(Point startPoint, Point endPoint) : start(startPoint), end(endPoint) {}
    
    double Length();
    Vector3D Direction();

private:
    Point start;
    Point end;
};

// TODO: check that both points needs to be in a one axis plane. 
// Add exception if needed.

#endif // LINE_HPP