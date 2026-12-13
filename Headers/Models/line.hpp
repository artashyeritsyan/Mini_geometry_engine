#ifndef LINE_HPP
#define LINE_HPP

#include "Models/shape.hpp"
#include "Models/vector.hpp"

class Line : public Shape {
public:
    Line(unsigned int id, const Vector3D& start, const Vector3D& end);

    double Length() const;
    Vector3D Direction() const;

private:
    Vector3D start;
    Vector3D end;
};

#endif // LINE_HPP
