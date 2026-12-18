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
                throw EngineException(ErrorCode::UnsupportedAction, "Unsupported object type for Add");
        }

    case ActionType::Update: {
        unsigned int id = command.id;

        if (id == 0) {
            throw EngineException(ErrorCode::InvalidId, "Id cannot be 0");
        }

        ObjectType type = part.GetType(id);

        if (type == ObjectType::Plane) {
            throw EngineException(ErrorCode::UnsupportedAction, "Planes cannot be updated");
        }

        if (!part.GetActivePlane().IsContain(id)) {
            throw EngineException(ErrorCode::OutsideActivePlane, "Object is not in the active plane");
        }

        switch (type) {
            case ObjectType::Plane:
                break;

            case ObjectType::Point:
                return std::make_unique<UpdatePoint>(part, command.args, id);

            case ObjectType::Line:
                return std::make_unique<UpdateLine>(part, command.args, id);

            case ObjectType::Circle:
                return std::make_unique<UpdateCircle>(part, command.args, id);
        }

        break;
    }

    case ActionType::Remove:
        return std::make_unique<RemoveAction>(part, command.id);
        
    case ActionType::Deactivate:
        return std::make_unique<Deactivate>(part);

    case ActionType::Activate:
        return std::make_unique<ActivatePlane>(part, command.id);
    }
    
    throw EngineException(ErrorCode::UnsupportedAction, "Other actions are not supported yet");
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
    return part.UpdateCircle(id, position, parameters.diameter);
}

unsigned int Deactivate::Execute()
{
    return part.DeactivatePlane();
}

unsigned int ActivatePlane::Execute()
{
    return part.ActivatePlane(id);
}
