#include "Models/line.hpp"
#include "Exception/exception.hpp"

#include <cmath>

namespace {

bool isShareSamePlane(const Vector3D& a, const Vector3D& b) {
    return (std::abs(a.x) < EPSILON && std::abs(b.x) < EPSILON) ||
           (std::abs(a.y) < EPSILON && std::abs(b.y) < EPSILON) ||
           (std::abs(a.z) < EPSILON && std::abs(b.z) < EPSILON);
}

} // namespace

Line::Line(unsigned int id, const Vector3D& startPos, const Vector3D& endPos) : Shape(id, ObjectType::Line), start(startPos), end(endPos) {
    if (!isShareSamePlane(start, end)) {
        throw EngineException("Line endpoints must share the same XY, XZ or YZ plane");
    }

    if (startPos.x == endPos.x && startPos.y == endPos.y && startPos.z == endPos.z) {
        throw EngineException("Line start and end points cannot be the same");
    }
}

double Line::Length() const {
    return (end - start).Length();
}

Vector3D Line::Direction() const {
    return end - start;
}

void Line::SetStartPos(const Vector3D& newPosition)
{
    if (isShareSamePlane(newPosition, end)) {
        start = newPosition;
    }
}

void Line::SetEndPos(const Vector3D& newPosition) {
    if (isShareSamePlane(start, newPosition)) {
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

