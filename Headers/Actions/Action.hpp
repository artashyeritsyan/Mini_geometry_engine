#ifndef ACTION_HPP
#define ACTION_HPP

#include "Part.hpp"


class Action {
public:
    explicit Action(Part& part) : part(part) {}
    virtual unsigned int Execute() = 0;
    virtual ~Action() = default;

protected:
    Part& part;  
};

#endif // ACTION_HPP