#include "point.hpp"

int main() {
    try {
        Point(1,2, 0);
    }
    catch (const MyException& e) {
        std::cout << e.what();
    }

    return 0;
}