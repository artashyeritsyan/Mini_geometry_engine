#include "AddActions.hpp"

// #include "../Enums/actionType.hpp"
#include "../Models/shape.hpp"

#include <functional>

// #include "../Models/vector.hpp"
// using argumentType = ActionArgs;

using actionCreator = std::function<std::unique_ptr<Action>(Part&, const ActionArgs&)>;
using actionsStruct = std::array<std::array<actionCreator, static_cast<int>(ObjectType::Count)>, 3>;


// TODO: Add commands 
actionsStruct actionList = {{
    {{
        [](Part& s, const ActionArgs& args){ return std::make_unique<AddPlane>(s, args); },
        [](Part& s, const ActionArgs& args){ return std::make_unique<AddPoint>(s, args); },
        [](Part& s, const ActionArgs& args){ return std::make_unique<AddLine>(s, args); },
        [](Part& s, const ActionArgs& args){ return std::make_unique<AddCircle>(s, args); },
    }},
    // {{
    //     [](Part& s, const ActionArgs& args){ return std::make_unique<UpdatePlane>(s, args); },
    //     [](Part& s, const ActionArgs& args){ return std::make_unique<UpdatePoint>(s, args); },
    //     [](Part& s, const ActionArgs& args){ return std::make_unique<UpdateLine>(s, args); },
    //     [](Part& s, const ActionArgs& args){ return std::make_unique<UpdateCircle>(s, args); },
    // }}
}

};

void AddPlane::Execute()
{
    part.CreatePlane(position, parameters.direction, parameters.size);
}

void AddPoint::Execute()
{
    part.CreatePoint(position);
}

void AddLine::Execute()
{
    part.CreateLine(position, parameters.end);
}

void AddCircle::Execute()
{
    part.CreateCircle(position, parameters.diameter);
}

