#ifndef ACTION_HPP
#define ACTION_HPP

#include <array>

#include <functional>
#include <memory>


#include "../Sketch.hpp"


class Action {
public:
    explicit Action(Sketch& sketch) : sketch(sketch) {}
    virtual void Execute() = 0;
    virtual ~Action() = default;

protected:
    Sketch& sketch;  
};

#endif // ACTION_HPP