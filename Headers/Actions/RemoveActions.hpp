#ifndef REMOVE_ACTION_HPP
#define REMOVE_ACTION_HPP

#include "Actions/Action.hpp"
#include <cstddef>

class RemoveAction : public Action {

    RemoveAction();

    // virtual void Execute() = 0;

private:
    std::size_t id;
    
};

#endif // REMOVE_ACTION_HPP