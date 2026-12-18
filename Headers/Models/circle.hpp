#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "Models/shape.hpp"
#include "Models/vector.hpp"

class Circle : public Shape {
public:
    Circle(unsigned int id, const Vector3D& center, double diameter);

    double GetDiameter() const;
    void SetDiameter(double diameter);

    const Vector3D& GetPosition() const;
    void SetPosition(const Vector3D& position);

    static void ValidateDiameter(double diameter);

private:
    Vector3D center;
    double diameter;
};

#endif // CIRCLE_HPP
