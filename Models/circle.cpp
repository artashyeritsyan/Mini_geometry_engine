#include "circle.hpp"

#include "../Exception/exception.hpp"

Circle::Circle (double circle_diameter, double pos_x, double pos_y, double pos_z) : Shape(ShapeType::Circle_e), diameter(circle_diameter), center(pos_x, pos_y, pos_z) 
{
    CheckDiameterValidity(diameter);
}
Circle::Circle (double circle_diameter, Point position) : Shape(ShapeType::Circle_e), diameter(circle_diameter), center(position)
{
    CheckDiameterValidity(diameter);
}

bool Circle::CheckDiameterValidity(double diameter) {
    if (diameter  <= 0) {
        throw EngineException("Circle diameter must be greater than 0");
    }

    return true;
}

double Circle::GetDiameter() {
    return diameter;
}

void Circle::SetDiameter(double new_diameter) {
    if (CheckDiameterValidity(new_diameter)) {
        diameter = new_diameter;
    }
}

const Vector3D& Circle::GetPosition() {
    return center.GetPosition();
}

void Circle::SetPosition(const Vector3D& position) {
    center.SetPosition(position);
}

void Circle::SetPosition(double pos_x, double pos_y, double pos_z) {
    center = Point(pos_x, pos_y, pos_z);
}