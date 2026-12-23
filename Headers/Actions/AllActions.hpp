#ifndef ALL_ACTIONS_HPP
#define ALL_ACTIONS_HPP

#include "Actions/Action.hpp"

#include "Models/shapeParams.hpp"

#include <memory>
#include <vector>

struct Command;


class AddPlane : public Action {
public:
    AddPlane(Part& part, const Vector3D& position, const PlaneParams& parameters)
        : Action(part), position(position), parameters(parameters) {}
    unsigned int Execute() override;

private:
    Vector3D position;
    PlaneParams parameters;
};

class AddPoint : public Action {
public:
    AddPoint(Part& part, const Vector3D& position)
        : Action(part), position(position) {}
    unsigned int Execute() override;

private:
    Vector3D position;
};

class AddLine : public Action {
public:
    AddLine(Part& part, const Vector3D& position, const LineParams& parameters)
        : Action(part), position(position), parameters(parameters) {}
    unsigned int Execute() override;
private:
    Vector3D position;
    LineParams parameters;
};

class AddCircle : public Action {
public:
    AddCircle(Part& part, const Vector3D& position, const CircleParams& parameters)
        : Action(part), position(position), parameters(parameters) {}
    unsigned int Execute() override;
private:
    Vector3D position;
    CircleParams parameters;
};


// -------------------- Update Actions -------------------- //
class UpdatePoint : public Action {
public:
    UpdatePoint(Part& part, const Vector3D& position, unsigned int id)
        : Action(part), position(position), id(id) {}
    unsigned int Execute() override;

private:
    Vector3D position;
    unsigned int id;
};

class UpdateLine : public Action {
public:
    UpdateLine(Part& part, const Vector3D& position, const LineParams& parameters, unsigned int id)
        : Action(part), position(position), parameters(parameters), id(id) {}
    unsigned int Execute() override;
private:
    Vector3D position;
    LineParams parameters;
    unsigned int id;
};

class UpdateCircle : public Action {
public:
    UpdateCircle(Part& part, const Vector3D& position, const CircleParams& parameters, unsigned int id)
        : Action(part), position(position), parameters(parameters), id(id) {}
    unsigned int Execute() override;
private:
    Vector3D position;
    CircleParams parameters;
    unsigned int id;
};


// -------------------- Remove Action -------------------- //
class RemoveAction : public Action {
public:
    RemoveAction(Part& part, const std::vector<unsigned int>& ids) : Action(part), ids(ids) {}
    unsigned int Execute() override;

private:
    std::vector<unsigned int> ids;
};


// -------------------- Deactivate Actions -------------------- //
class Deactivate : public Action {
public:
    Deactivate(Part& part) : Action(part) {}
    unsigned int Execute() override;
};



// -------------------- Activate Actions -------------------- //
class ActivatePlane : public Action {
public:
    ActivatePlane(Part& part, unsigned int id) : Action(part), id(id) {}
    unsigned int Execute() override;

private:
    unsigned int id;
};


// -------------------- Extrude Actions -------------------- //

class ExtrudeAction : public Action {  /// TODO: Make the extrudeDirection to be a bool or just a int with values 0 or 1 for up or down extrudes
public:
    ExtrudeAction(Part& part, const std::vector<unsigned int>& ids, int extrudeDirection, double height) : Action(part), ids(ids) {}
    unsigned int Execute() override;

private:
    std::vector<unsigned int> ids;
};


std::unique_ptr<Action> CreateAction(Part& part, const Command& command);

#endif // ALL_ACTIONS_HPP