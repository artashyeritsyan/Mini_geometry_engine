#include "circle.hpp"

Circle::Circle (double circle_diameter = 1, double pos_x = 0, double pos_y = 0, double pos_z = 0) : Shape(ShapeType::Circle_e), diameter(circle_diameter), center(pos_x, pos_y, pos_z) 
{
    CheckDiameterValidity(diameter);
}
Circle::Circle (double circle_diameter = 1, Point position = {0,0,0}) : Shape(ShapeType::Circle_e), diameter(circle_diameter), center(position)
{
    CheckDiameterValidity(diameter);
}

bool Circle::CheckDiameterValidity(const double& diameter) {
    if (diameter  <= 0) {
        throw EngineException("At least 1 coordinate needs to be 0");
    }

    return true;
}

double Circle::GetDiameter() {
    return diameter;
}

void Circle::SetDiameter(const double& new_diameter) {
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

void Circle::SetPosition(const double& pos_x, const double& pos_y, const double& pos_z) {
    center = Point(pos_x, pos_y, pos_z);
}