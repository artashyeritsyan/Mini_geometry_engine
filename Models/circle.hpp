#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"
#include "vector.hpp"

class Circle : public Shape {
public:
    Circle(ObjectId id, const Vector3D& center, double diameter);

    double GetDiameter() const;
    void SetDiameter(double diameter);

    const Vector3D& GetPosition() const;
    void SetPosition(const Vector3D& position);

private:
    static bool CheckDiameterValidity(double diameter);

private:
    Vector3D center;
    double diameter;
};

#endif // CIRCLE_HPP
