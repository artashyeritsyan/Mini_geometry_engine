#include <iostream>

class MyException : public std::exception {
public:
    MyException(const char* msg) : message(msg) {}

    const char* what() const noexcept {
        return message.c_str();
    }

private:
    std::string message;
};