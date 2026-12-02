#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "point.hpp"

class Circle {
public: 
    Circle (double circle_diameter = 1, double pos_x = 0, double pos_y = 0, double pos_z = 0) : diameter(circle_diameter), center(pos_x, pos_y, pos_z) {
        CheckDiameterValidity(diameter);
    }
    Circle (double circle_diameter = 1, Point position) : center(position), diameter(circle_diameter) {
        CheckDiameterValidity(diameter);
    }
    
    double GetDiameter();  
    void SetDiameter(const double& diameter);
    
    const Vector3D& GetPosition();
    void SetPosition(const Vector3D& position);
    void SetPosition(const double& pos_x, const double& pos_y, const double& pos_z);

private:
    bool CheckDiameterValidity(const double& diameter);

private:
    double diameter;
    Point center;
};

#endif // CIRCLE_HPP