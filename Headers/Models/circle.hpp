#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "Models/shape.hpp"
#include "Models/vector.hpp"

class Circle : public Shape {
public:
    Circle(unsigned int id, const Vector3D& center, double radius);

    double GetRadius() const;
    void SetRadius(double radius);

    const Vector3D& GetPosition() const;
    void SetPosition(const Vector3D& position);

    static void ValidateRadius(double radius);

private:
    Vector3D center;
    double radius;
};

#endif // CIRCLE_HPP
