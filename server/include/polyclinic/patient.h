#pragma once
#include <string>

class Patient {
public:
    Patient(std::string id, std::string fullName, std::string phone, int birthYear);

    const std::string& id()       const noexcept { return id_; }
    const std::string& fullName() const noexcept { return fullName_; }
    const std::string& phone()    const noexcept { return phone_; }
    int birthYear()               const noexcept { return birthYear_; }

    std::string describe() const;

private:
    void validate() const;

    std::string id_;
    std::string fullName_;
    std::string phone_;
    int birthYear_ = 0;
};