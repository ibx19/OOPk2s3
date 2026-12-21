#pragma once
#include <stdexcept>
#include <string>

class PolyclinicException : public std::runtime_error {
public:
    PolyclinicException(int httpStatus, std::string errorCode, const std::string& message)
        : std::runtime_error(message),
          httpStatus_(httpStatus),
          errorCode_(std::move(errorCode)) {}

    int httpStatus() const noexcept { return httpStatus_; }
    const std::string& errorCode() const noexcept { return errorCode_; }

private:
    int httpStatus_;
    std::string errorCode_;
};

// 400 VALIDATION
class ValidationException final : public PolyclinicException {
public:
    explicit ValidationException(const std::string& message)
        : PolyclinicException(400, "VALIDATION", message) {}
};

// 404 NOT_FOUND
class NotFoundException final : public PolyclinicException {
public:
    explicit NotFoundException(const std::string& message)
        : PolyclinicException(404, "NOT_FOUND", message) {}
};

// 409 CONFLICT
class ConflictException final : public PolyclinicException {
public:
    explicit ConflictException(const std::string& message)
        : PolyclinicException(409, "CONFLICT", message) {}
};
