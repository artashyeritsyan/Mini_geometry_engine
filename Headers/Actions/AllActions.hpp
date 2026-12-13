#ifndef ALL_ACTIONS_HPP
#define ALL_ACTIONS_HPP

#include "Actions/Action.hpp"

#include "Models/shapeParams.hpp"

#include <memory>

struct Command;


class AddPlane : public Action {
public:
    AddPlane(Part& part, const ActionArgs& args) : Action(part), position(args.position), parameters(std::get<PlaneParams>(args.params)) {}  
    unsigned int Execute() override;

private:
    Vector3D position;
    PlaneParams parameters;
};

class AddPoint : public Action {
public:
    AddPoint(Part& part, const ActionArgs& args) : Action(part), position(args.position) {}
    unsigned int Execute() override;

private:
    Vector3D position;
};

class AddLine : public Action {
public:
    AddLine(Part& part, const ActionArgs& args) : Action(part), position(args.position), parameters(std::get<LineParams>(args.params)) {}
    unsigned int Execute() override;
private:
    Vector3D position;
    LineParams parameters;  
};

class AddCircle : public Action {
public:
    AddCircle(Part& part, const ActionArgs& args) : Action(part), position(args.position), parameters(std::get<CircleParams>(args.params)) {}
    unsigned int Execute() override;
private:
    Vector3D position;
    CircleParams parameters;
};


// -------------------- Update Actions -------------------- //
// Not implemented yet

class UpdatePlane : public Action {
public:
    UpdatePlane(const ActionArgs& args) : Action(part), position(args.position), parameters(std::get<PlaneParams>(args.params)) {}  
    unsigned int Execute() override;

private:
    Vector3D position;
    PlaneParams parameters;
};

class UpdatePoint : public Action {
public:
    UpdatePoint(const ActionArgs& args) : Action(part), position(args.position) {}
    unsigned int Execute() override;

private:
    Vector3D position;
};

class UpdateLine : public Action {
public:
    UpdateLine(const ActionArgs& args) : Action(part), position(args.position), parameters(std::get<LineParams>(args.params)) {}
    unsigned int Execute() override;
private:
    Vector3D position;
    LineParams parameters;  
};

class UpdateCircle : public Action {
public:
    UpdateCircle(const ActionArgs& args) : Action(part), position(args.position), parameters(std::get<CircleParams>(args.params)) {}
    unsigned int Execute() override;
private:
    Vector3D position;
    CircleParams parameters;
};

// -------------------- Remove Actions -------------------- //

class RemoveAction : public Action {
public:
    RemoveAction(Part& part, unsigned int id) : Action(part), id(id) {}
    unsigned int Execute() override;

private:
    unsigned int id;
};

std::unique_ptr<Action> CreateAction(Part& part, const Command& command);

#endif // ALL_ACTIONS_HPP