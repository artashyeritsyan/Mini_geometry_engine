#ifndef SHAPE_PARAMS_HPP
#define SHAPE_PARAMS_HPP

#include <variant>

#include "Enums/directions.hpp"
#include "Models/vector.hpp"

struct PlaneParams  { 
    double size;
    Direction direction;
};
 
struct LineParams   { 
    Vector3D end;
};

struct CircleParams { 
    double diameter; 
};

using ShapeParams = std::variant<std::monostate, PlaneParams, LineParams, CircleParams>;

#endif // SHAPE_PARAMS_HPP