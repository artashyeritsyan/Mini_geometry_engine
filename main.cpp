#include <iostream>

#include "Controller.hpp"

int main() {
    try {
        Controller controller;
        controller.RunProgram();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
