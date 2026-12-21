#include "Controller.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        Controller controller;
        controller.RunProgram();
    }
    catch (const std::exception& e) {
        std::cerr << "Server error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
