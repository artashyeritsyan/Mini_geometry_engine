#ifndef EXCEPTION_HPP
#define EXCEPTION_HPP

#include <exception>
#include <string>

class EngineException : public std::exception {
public:
    EngineException(const char* msg) : message(msg) {}
    EngineException(const std::string& msg) : message(msg) {}

    const char* what() const noexcept {
        return message.c_str();
    }

private:
    std::string message;
};

#endif // EXCEPTION_HPP