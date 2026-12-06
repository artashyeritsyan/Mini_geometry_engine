#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "point.hpp"
#include "shape.hpp"

class Circle : public Shape { 
public: 
    explicit Circle (double circle_diameter = 1, double pos_x = 0, double pos_y = 0, double pos_z = 0);
    Circle (double circle_diameter, Point position);
    
    double GetDiameter();  
    void SetDiameter(double diameter);
    
    const Vector3D& GetPosition();
    void SetPosition(const Vector3D& position);
    void SetPosition(double pos_x, double pos_y, double pos_z);

private:
    bool CheckDiameterValidity(double diameter);

private:
    double diameter;
    Point center;
};

#endif // CIRCLE_HPP