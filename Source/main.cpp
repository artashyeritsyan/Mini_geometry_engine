#include "Controller.hpp"

#include <exception>

int main() {
    try {
        Controller controller;
        controller.RunProgram();
    }
    catch (const std::exception&) {
        return 1;
    }

    return 0;
}
