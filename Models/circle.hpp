#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "point.hpp"
#include "shape.hpp"

class Circle : Shape {
public: 
    Circle (double circle_diameter, double pos_x, double pos_y, double pos_z);
    Circle (double circle_diameter, Point position);
    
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