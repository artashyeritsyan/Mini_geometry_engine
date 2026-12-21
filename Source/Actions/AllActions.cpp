#include "Actions/AllActions.hpp"

#include "Exception/exception.hpp"
#include "Parser/CommandParser.hpp"

#include <variant>


std::unique_ptr<Action> CreateAction(Part& part, const Command& command)
{
    const bool needsId = command.action == ActionType::Update ||
                         command.action == ActionType::Remove ||
                         command.action == ActionType::Activate;
    if (needsId && command.id == 0) {
        throw EngineException(ErrorCode::InvalidId, "Id cannot be 0");
    }

    switch (command.action) {
    case ActionType::Add:
        switch (command.object) {
            case ObjectType::Plane:
                return std::make_unique<AddPlane>(part, command.position, std::get<PlaneParams>(command.params));
            case ObjectType::Point:
                return std::make_unique<AddPoint>(part, command.position);
            case ObjectType::Line:
                return std::make_unique<AddLine>(part, command.position, std::get<LineParams>(command.params));
            case ObjectType::Circle:
                return std::make_unique<AddCircle>(part, command.position, std::get<CircleParams>(command.params));
            default:
                throw EngineException(ErrorCode::UnsupportedAction, "Unsupported object type for Add");
        }

    case ActionType::Update: {
        const unsigned int id = command.id;

        switch (command.object) {
            case ObjectType::Plane:
                throw EngineException(ErrorCode::UnsupportedAction, "Planes cannot be updated");

            case ObjectType::Point:
                return std::make_unique<UpdatePoint>(part, command.position, id);

            case ObjectType::Line:
                return std::make_unique<UpdateLine>(part, command.position, std::get<LineParams>(command.params), id);

            case ObjectType::Circle:
                return std::make_unique<UpdateCircle>(part, command.position, std::get<CircleParams>(command.params), id);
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
    return part.CreateCircle(position, parameters.radius);
}

unsigned int RemoveAction::Execute()
{
    part.Remove(id);
    return id;
}

unsigned int UpdatePoint::Execute()
{
    return part.UpdatePoint(id, position);
}

unsigned int UpdateLine::Execute()
{
    return part.UpdateLine(id, position, parameters.end);
}

unsigned int UpdateCircle::Execute()
{
    return part.UpdateCircle(id, position, parameters.radius);
}

unsigned int Deactivate::Execute()
{
    return part.DeactivatePlane();
}

unsigned int ActivatePlane::Execute()
{
    return part.ActivatePlane(id);
}
