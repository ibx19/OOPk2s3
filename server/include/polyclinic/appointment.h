#pragma once
#include <string>

enum class AppointmentStatus {
    Scheduled,
    Completed,
    Cancelled
};

class Appointment {
public:
    Appointment(std::string id, std::string doctorId, std::string patientName,
                std::string policyNumber, std::string dateTime,
                AppointmentStatus status = AppointmentStatus::Scheduled);

    const std::string& id()           const noexcept { return id_; }
    const std::string& doctorId()     const noexcept { return doctorId_; }
    const std::string& patientName()  const noexcept { return patientName_; }
    const std::string& policyNumber() const noexcept { return policyNumber_; }
    const std::string& dateTime()     const noexcept { return dateTime_; }
    AppointmentStatus status()        const noexcept { return status_; }

    void cancel();
    std::string statusString() const;
    std::string describe() const;

private:
    void validate() const;

    std::string id_;
    std::string doctorId_;
    std::string patientName_;
    std::string policyNumber_;
    std::string dateTime_;
    AppointmentStatus status_;
};
