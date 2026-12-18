#pragma once
#include <string>

enum class AppointmentStatus {
    Scheduled,
    Cancelled
};

class Appointment {
public:
    Appointment(std::string id, std::string doctorId, std::string patientId,
                std::string dateTime, AppointmentStatus status = AppointmentStatus::Scheduled);

    const std::string& id()        const noexcept { return id_; }
    const std::string& doctorId()  const noexcept { return doctorId_; }
    const std::string& patientId() const noexcept { return patientId_; }
    const std::string& dateTime()  const noexcept { return dateTime_; }
    AppointmentStatus status()     const noexcept { return status_; }

    void cancel();
    std::string describe() const;

private:
    void validate() const;

    std::string id_;
    std::string doctorId_;
    std::string patientId_;
    std::string dateTime_;
    AppointmentStatus status_;
};