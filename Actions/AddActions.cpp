#include "AddActions.hpp"

#include "../Enums/actionType.hpp"
#include "../Models/shape.hpp"

#include "../Models/vector.hpp"
// using argumentType = ActionArgs;

using actionCreator = std::function<std::unique_ptr<Action>(Sketch&, const ActionArgs&)>;
using actionsStruct = std::array<std::array<actionCreator, static_cast<int>(ObjectType::Count)>, 3>;


// TODO: Add commands 
actionsStruct actionList = {{
    {{
        [](Sketch& s, const ActionArgs& args){ return std::make_unique<AddPlane>(s, args); },
        [](Sketch& s, const ActionArgs& args){ return std::make_unique<AddPoint>(s, args); },
        [](Sketch& s, const ActionArgs& args){ return std::make_unique<AddLine>(s, args); },
        [](Sketch& s, const ActionArgs& args){ return std::make_unique<AddCircle>(s, args); },
    }},
    // {{
    //     [](Sketch& s, const ActionArgs& args){ return std::make_unique<UpdatePlane>(s, args); },
    //     [](Sketch& s, const ActionArgs& args){ return std::make_unique<UpdatePoint>(s, args); },
    //     [](Sketch& s, const ActionArgs& args){ return std::make_unique<UpdateLine>(s, args); },
    //     [](Sketch& s, const ActionArgs& args){ return std::make_unique<UpdateCircle>(s, args); },
    // }}
}

};

void AddPlane::Execute()
{
    sketch.CreatePlane(position, parameters.direction, parameters.size);
}

void AddPoint::Execute()
{
    sketch.CreatePoint(position);
}

void AddLine::Execute()
{
    sketch.CreateLine(position, parameters.end);
}

void AddCircle::Execute()
{
    sketch.CreateCircle(position, parameters.diameter);
}

