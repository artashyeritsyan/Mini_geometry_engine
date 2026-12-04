#include "circle.hpp"

bool Circle::CheckDiameterValidity(const double& diameter) {
    if (diameter  <= 0) {
        throw MyException("At least 1 coordinate needs to be 0");
        return false;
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