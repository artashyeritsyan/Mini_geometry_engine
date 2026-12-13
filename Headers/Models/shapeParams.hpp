#ifndef SHAPE_PARAMS_HPP
#define SHAPE_PARAMS_HPP

#include <variant>

#include "Enums/directions.hpp"
#include "Models/vector.hpp"

struct PlaneParams  { 
    double size;
    Direction direction;
};
 
struct PointParams  { }; 

struct LineParams   { 
    Vector3D end;
};

struct CircleParams { 
    double diameter; 
};

using ShapeParams = std::variant<PlaneParams, PointParams, LineParams, CircleParams>;

struct ActionArgs {
    Vector3D    position;   // Constant for all actions.
    ShapeParams params;     // Diffeent parts 
};


#endif // SHAPE_PARAMS_HPP