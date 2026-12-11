#pragma once
#include <string>

class Doctor {
public:
    Doctor(std::string id, std::string fullName, std::string specialty,
           int cabinet, bool isAvailable = true);

    const std::string& id()        const noexcept { return id_; }
    const std::string& fullName()  const noexcept { return fullName_; }
    const std::string& specialty() const noexcept { return specialty_; }
    int cabinet()                  const noexcept { return cabinet_; }
    bool isAvailable()             const noexcept { return isAvailable_; }

    void closeAppointmentSlot();
    void openAppointmentSlot();
    std::string describe() const;

private:
    void validate() const;

    std::string id_;
    std::string fullName_;
    std::string specialty_;
    int cabinet_ = 0;
    bool isAvailable_ = true;
};
