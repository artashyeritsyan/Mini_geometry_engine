#ifndef SHAPE_PARAMS_HPP
#define SHAPE_PARAMS_HPP

#include <variant>

#include "Enums/directions.hpp"
#include "Models/vector.hpp"

struct PlaneParams { 
    double size;
    PlaneDirection direction;
};

struct LineParams {
    Vector3D end;
};

struct CircleParams { 
    double radius;
};

using ShapeParams = std::variant<std::monostate, PlaneParams, LineParams, CircleParams>;

#endif // SHAPE_PARAMS_HPP