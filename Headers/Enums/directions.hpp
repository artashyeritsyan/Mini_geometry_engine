#ifndef DIRECTIONS_HPP
#define DIRECTIONS_HPP

enum class PlaneDirection {
    Front,
    Back,
    Right,
    Left,
    Top,
    Bottom
};

enum class ExtrudeDirection {
    Positive = 0,
    Negative = 1
};

#endif // DIRECTIONS_HPP