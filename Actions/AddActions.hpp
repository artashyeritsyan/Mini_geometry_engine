#ifndef ADD_ACTION_HPP
#define ADD_ACTION_HPP

#include "Action.hpp"

#include "../Models/shapeParams.hpp"


class AddPlane : public Action {
public:
    AddPlane(Sketch& sketch, const ActionArgs& args) : Action(sketch), position(args.position), parameters(std::get<PlaneParams>(args.params)) {}  
    void Execute();

private:
    Vector3D position;
    PlaneParams parameters;
};

class AddPoint : public Action {
public:
    AddPoint(Sketch& sketch, const ActionArgs& args) : Action(sketch), position(args.position) {}
    void Execute();

private:
    Vector3D position;
};

class AddLine : public Action {
public:
    AddLine(Sketch& sketch, const ActionArgs& args) : Action(sketch), position(args.position), parameters(std::get<LineParams>(args.params)) {}
    void Execute();
private:
    Vector3D position;
    LineParams parameters;  
};

class AddCircle : public Action {
public:
    AddCircle(Sketch& sketch, const ActionArgs& args) : Action(sketch), position(args.position), parameters(std::get<CircleParams>(args.params)) {}
    void Execute();
private:
    Vector3D position;
    CircleParams parameters;
};


// -------------------- Update Actions -------------------- //
// Not implemented yet

class UpdatePlane : public Action {
public:
    UpdatePlane(const ActionArgs& args) : Action(sketch), position(args.position), parameters(std::get<PlaneParams>(args.params)) {}  
    void Execute();

private:
    Vector3D position;
    PlaneParams parameters;
};

class UpdatePoint : public Action {
public:
    UpdatePoint(const ActionArgs& args) : Action(sketch), position(args.position) {}
    void Execute();

private:
    Vector3D position;
};

class UpdateLine : public Action {
public:
    UpdateLine(const ActionArgs& args) : Action(sketch), position(args.position), parameters(std::get<LineParams>(args.params)) {}
    void Execute();
private:
    Vector3D position;
    LineParams parameters;  
};

class UpdateCircle : public Action {
public:
    UpdateCircle(const ActionArgs& args) : Action(sketch), position(args.position), parameters(std::get<CircleParams>(args.params)) {}
    void Execute();
private:
    Vector3D position;
    CircleParams parameters;
};

#endif // ADD_ACTION_HPP