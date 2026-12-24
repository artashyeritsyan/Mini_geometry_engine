#ifndef ACTION_HPP
#define ACTION_HPP

#include <variant>
#include "Topology/topology.hpp"

using ActionResult = std::variant<unsigned int, Topology>;

class Part;

class Action {
public:
    explicit Action(Part& part) : part(part) {}
    virtual ActionResult Execute() = 0;
    virtual ~Action() = default;

protected:
    Part& part;
};

#endif // ACTION_HPP
