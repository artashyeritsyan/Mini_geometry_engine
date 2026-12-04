#include "point.hpp"

int main() {
    try {
        Point(1,2, 0);
    }
    catch (const EngineException& e) {
        std::cout << e.what();
    }

    return 0;
}