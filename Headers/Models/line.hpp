#ifndef LINE_HPP
#define LINE_HPP

#include "Models/shape.hpp"
#include "Models/vector.hpp"

class Line : public Shape {
public:
    Line(unsigned int id, const Vector3D& startPos, const Vector3D& endPos);

    double Length() const;
    Vector3D Direction() const;

    void SetStartPos(const Vector3D&);
    void SetEndPos(const Vector3D&);
    void SetPositions(Vector3D startPos, Vector3D endPos);

    const Vector3D& GetStartPos() const;
    const Vector3D& GetEndPos() const;

private:
    Vector3D start;
    Vector3D end;
};

#endif // LINE_HPP
