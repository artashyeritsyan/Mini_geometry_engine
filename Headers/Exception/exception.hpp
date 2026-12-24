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
    UnsupportedAction,
    HaveAnActivePlane,
    InternalError,
    IncorrectValue
};

inline const char* ErrorCodeName(ErrorCode code)
{
    switch (code) {
    case ErrorCode::InvalidCommand: return "InvalidCommand";
    case ErrorCode::InvalidId: return "InvalidId";
    case ErrorCode::ObjectNotFound: return "ObjectNotFound";
    case ErrorCode::WrongObjectType: return "WrongObjectType";
    case ErrorCode::NoActivePlane: return "NoActivePlane";
    case ErrorCode::OutsideActivePlane: return "OutsideActivePlane";
    case ErrorCode::OutOfBounds: return "OutOfBounds";
    case ErrorCode::InvalidGeometry: return "InvalidGeometry";
    case ErrorCode::UnsupportedAction: return "UnsupportedAction";
    case ErrorCode::HaveAnActivePlane: return "HaveAnActivePlane";
    case ErrorCode::InternalError: return "InternalError";
    case ErrorCode::IncorrectValue: return "IncorrectValue";
    }
    return "InternalError";
}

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