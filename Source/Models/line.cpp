#include "Models/line.hpp"
#include "Exception/exception.hpp"

namespace {

void ValidateEndpoints(const Vector3D& start, const Vector3D& end) {
    const Vector3D delta = end - start;
    delta.ValidateFinite();
    if (delta.Length() < EPSILON) {
        throw EngineException(ErrorCode::InvalidGeometry, "Line start and end points cannot be the same");
    }
}

} // namespace

Line::Line(unsigned int id, const Vector3D& startPos, const Vector3D& endPos)
    : Shape(id, ObjectType::Line), start(startPos), end(endPos)
{
    ValidateEndpoints(start, end);
}

void Line::SetPositions(Vector3D startPos, Vector3D endPos)
{
    ValidateEndpoints(startPos, endPos);
    start = startPos;
    end = endPos;
}

double Line::Length() const {
    return (end - start).Length();
}

Vector3D Line::Direction() const {
    return end - start;
}

const Vector3D& Line::GetStartPos() const
{
    return start;
}

const Vector3D& Line::GetEndPos() const
{
    return end;
}