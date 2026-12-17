#include "Actions/AllActions.hpp"

#include "Models/shape.hpp"
#include "Exception/exception.hpp"
#include "Parser/CommandParser.hpp"


/// TODO: Make the action creation more generic instead of this switch 
std::unique_ptr<Action> CreateAction(Part& part, const Command& command)
{
    switch (command.action) {
    case ActionType::Add:
        switch (command.object) {
            case ObjectType::Plane:
                return std::make_unique<AddPlane>(part, command.args);
            case ObjectType::Point:
                return std::make_unique<AddPoint>(part, command.args);
            case ObjectType::Line:
                return std::make_unique<AddLine>(part, command.args);
            case ObjectType::Circle:
                return std::make_unique<AddCircle>(part, command.args);
            default:
                throw EngineException("Unsupported object type for Add");
        }

    case ActionType::Update:
        if (command.id != 0) {
            unsigned int id = command.id;
            if (!part.GetActivePlane().IsContain(id)) {
                /// TODO: throw an exception that
            }
            
            switch (part.GetType(id)) {
                case ObjectType::Plane:
                    /// TODO: throw an exception that the Plane Cant be updated/modified
                    break;

                case ObjectType::Point:
                    return std::make_unique<UpdatePoint>(part, command.args, id);
                case ObjectType::Line:
                    return std::make_unique<UpdateLine>(part, command.args, id);
                case ObjectType::Circle:
                    return std::make_unique<UpdateCircle>(part, command.args, id);
            }

        } else {
            /// TODO: throw an exception that Id cant be 0
        }
        /// TODO: Fully change the actionStruct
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

unsigned int UpdatePoint::Execute()
{
    part.UpdatePoint(id, position);
    return id;   
}

unsigned int UpdateLine::Execute()
{
    part.UpdateLine(id, position, parameters.end);
    return id;
}

unsigned int UpdateCircle::Execute()
{
    return 0;
}
