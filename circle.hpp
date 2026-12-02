#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "point.hpp"

class Circle {
public: 
    Circle (double pos_x = 0, double pos_y = 0, double circle_diameter = 1) : center(pos_x, pos_y), diameter(circle_diameter) {
        CheckCircleValidity();
    }
    Circle (Point position, double circle_diameter = 1) : center(position), diameter(circle_diameter) {
        CheckCircleValidity();
    }

private:
    void CheckCircleValidity() {
        if (diameter  <= 0) {
            // throw an exception
        }
    }

private:
    double diameter;
    Point center;
};

#endif // CIRCLE_HPP