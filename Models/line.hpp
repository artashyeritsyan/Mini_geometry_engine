#ifndef LINE_HPP
#define LINE_HPP

#include "shape.hpp"
#include "vector.hpp"

class Line : public Shape {
public:
    Line(ObjectId id, const Vector3D& start, const Vector3D& end);

    double Length() const;
    Vector3D Direction() const;

private:
    Vector3D start;
    Vector3D end;
};

#endif // LINE_HPP
