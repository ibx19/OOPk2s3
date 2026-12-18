#include "polyclinic/appointment.h"
#include <stdexcept>
#include <utility>

Appointment::Appointment(std::string id, std::string doctorId, std::string patientId,
                         std::string dateTime, AppointmentStatus status)
    : id_(std::move(id)),
      doctorId_(std::move(doctorId)),
      patientId_(std::move(patientId)),
      dateTime_(std::move(dateTime)),
      status_(status) {
    validate();
}

void Appointment::validate() const {
    if (id_.empty() || doctorId_.empty() || patientId_.empty())
        throw std::invalid_argument("ID приёма, врача и пациента обязательны");
    if (dateTime_.empty())
        throw std::invalid_argument("Дата и время приёма не заданы");
}

void Appointment::cancel() {
    if (status_ == AppointmentStatus::Cancelled)
        throw std::logic_error("Приём уже отменён");
    status_ = AppointmentStatus::Cancelled;
}

std::string Appointment::describe() const {
    return "Приём [" + id_ + "] врач=" + doctorId_ + ", пациент=" + patientId_ +
           ", время=" + dateTime_ +
           (status_ == AppointmentStatus::Scheduled ? " [активен]" : " [отменён]");
}