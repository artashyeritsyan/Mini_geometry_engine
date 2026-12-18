#include "Models/line.hpp"
#include "Exception/exception.hpp"

#include <cmath>

namespace {

bool IsOnSameAxis(const Vector3D& a, const Vector3D& b) {
    return (std::abs(a.x) < EPSILON && std::abs(b.x) < EPSILON) ||
           (std::abs(a.y) < EPSILON && std::abs(b.y) < EPSILON) ||
           (std::abs(a.z) < EPSILON && std::abs(b.z) < EPSILON);
}

} // namespace

Line::Line(unsigned int id, const Vector3D& startPos, const Vector3D& endPos) : Shape(id, ObjectType::Line)
{
    SetPositions(startPos, endPos);
}

void Line::SetPositions(Vector3D startPos, Vector3D endPos)
{
    if (!IsOnSameAxis(startPos, endPos)) {
        throw EngineException(ErrorCode::InvalidGeometry, "Line endpoints must be on the same axis (XY, XZ or YZ)");
    }

    if (startPos.x == endPos.x && startPos.y == endPos.y && startPos.z == endPos.z) {
        throw EngineException(ErrorCode::InvalidGeometry, "Line start and end points cannot be the same");
    }

    start = startPos;
    end = endPos;
}

double Line::Length() const {
    return (end - start).Length();
}

Vector3D Line::Direction() const {
    return end - start;
}

void Line::SetStartPos(const Vector3D& newPosition)
{
    if (IsOnSameAxis(newPosition, end)) {
        start = newPosition;
    }
}

void Line::SetEndPos(const Vector3D& newPosition) {
    if (IsOnSameAxis(start, newPosition)) {
        end = newPosition;
    }
}

const Vector3D& Line::GetStartPos() const
{
    return start;
}

const Vector3D& Line::GetEndPos() const
{
    return end;
}

