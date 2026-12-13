#include "Actions/AllActions.hpp"

#include "Models/shape.hpp"
#include "Exception/exception.hpp"
#include "Parser/CommandParser.hpp"

#include <array>
#include <functional>



using actionCreator = std::function<std::unique_ptr<Action>(Part&, const ActionArgs&)>;
using actionsStruct = std::array<std::array<actionCreator, 4>, 3>;


/// TODO: Add commands 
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


/// TODO: Make the action creation more generic instead of this switch 
std::unique_ptr<Action> CreateAction(Part& part, const Command& command)
{
    switch (command.action) {
    case ActionType::Add:
        return actionList[0][static_cast<int>(command.object)](part, command.args);
    case ActionType::Remove:
        return std::make_unique<RemoveAction>(part, command.id);
    default:
        throw EngineException("Other actions areS not supported yet");
    }
}

unsigned int AddPlane::Execute()
{
    return part.CreatePlane(position, parameters.direction, parameters.size);
}

unsigned int AddPoint::Execute()
{
    return part.CreatePoint(position);
}

unsigned int AddLine::Execute()
{
    return part.CreateLine(position, parameters.end);
}

unsigned int AddCircle::Execute()
{
    return part.CreateCircle(position, parameters.diameter);
}

unsigned int RemoveAction::Execute()
{
    part.Remove(id);
    return id;
}
