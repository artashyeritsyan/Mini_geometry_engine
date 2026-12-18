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

// class UpdatePlane : public Action {
// public:
//     UpdatePlane(const ActionArgs& args) : Action(part), position(args.position), parameters(std::get<PlaneParams>(args.params)) {}  
//     unsigned int Execute() override;

// private:
//     Vector3D position;
//     PlaneParams parameters;
// };

class UpdatePoint : public Action {
public:
    UpdatePoint(Part& part, const ActionArgs& args, unsigned int id) : Action(part), position(args.position), id(id) {}
    unsigned int Execute() override;

private:
    Vector3D position;
    unsigned int id;
};

class UpdateLine : public Action {
public:
    UpdateLine(Part& part, const ActionArgs& args, unsigned int id) : Action(part), position(args.position), parameters(std::get<LineParams>(args.params)), id(id) {}
    unsigned int Execute() override;
private:
    Vector3D position;
    LineParams parameters;  
    unsigned int id;
};

class UpdateCircle : public Action {
public:
    UpdateCircle(Part& part, const ActionArgs& args, unsigned int id) : Action(part), position(args.position), parameters(std::get<CircleParams>(args.params)), id(id) {}
    unsigned int Execute() override;
private:
    Vector3D position;
    CircleParams parameters;
    unsigned int id;
};


// class UpdateAction : public Action {
// public:
//     UpdateAction(const ActionArgs& args, unsigned int id) : Action(part), position(args.position), parameters(std::get<LineParams>(args.params)) {}
//     unsigned int Execute() override;
// private:
//     Vector3D position;
//     LineParams parameters;  
// };



// -------------------- Remove Actions -------------------- //

class RemoveAction : public Action {
public:
    RemoveAction(Part& part, unsigned int id) : Action(part), id(id) {}
    unsigned int Execute() override;

private:
    unsigned int id;
};

class Deactivate : public Action {
public:
    Deactivate(Part& part) : Action(part) {}
    unsigned int Execute() override;
};

class ActivatePlane : public Action {
public:
    ActivatePlane(Part& part, unsigned int id) : Action(part), id(id) {}
    unsigned int Execute() override;

private:
    unsigned int id;
};



std::unique_ptr<Action> CreateAction(Part& part, const Command& command);

#endif // ALL_ACTIONS_HPP