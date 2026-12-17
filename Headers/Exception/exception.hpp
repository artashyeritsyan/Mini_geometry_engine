#ifndef EXCEPTION_HPP
#define EXCEPTION_HPP

#include <stdexcept>
#include <string>

enum class ErrorCode {
    InvalidCommand,
    InvalidId,
    ObjectNotFound,
    WrongObjectType,
    NoActivePlane,
    OutsideActivePlane,
    OutOfBounds,
    InvalidGeometry,
    UnsupportedAction
};

class EngineException : public std::runtime_error {
public:
    EngineException(ErrorCode code, const std::string& message)
        : std::runtime_error(message), code(code) {}

    ErrorCode GetCode() const
    {
        return code;
    }

private:
    ErrorCode code;
};

#endif // EXCEPTION_HPP