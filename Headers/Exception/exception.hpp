#ifndef EXCEPTION_HPP
#define EXCEPTION_HPP

#include <stdexcept>
#include <string>

/// TODO: change the current error types
enum class ErrorCode {
    InvalidCommand,
    InvalidId,
    ObjectNotFound,
    WrongObjectType,
    NoActivePlane,
    OutsideActivePlane,
    OutOfBounds,
    InvalidGeometry,
    UnsupportedAction,
    HaveAnActivePlane
};  /// TODO: Add more ErrorCodes for each type of error, to make it understandable for user (rename to ErrorMessages). 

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