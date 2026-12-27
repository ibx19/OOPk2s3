#include "polyclinic/appointment.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>

Appointment::Appointment(std::string id, std::string doctorId, std::string patientName,
                         std::string policyNumber, std::string dateTime,
                         AppointmentStatus status)
    : id_(std::move(id)),
      doctorId_(std::move(doctorId)),
      patientName_(std::move(patientName)),
      policyNumber_(std::move(policyNumber)),
      dateTime_(std::move(dateTime)),
      status_(status) {
    validate();
}

void Appointment::validate() const {
    if (id_.empty() || doctorId_.empty())
        throw std::invalid_argument("ID приёма и врача обязательны");
    if (patientName_.size() < 2 || patientName_.size() > 200)
        throw std::invalid_argument("ФИО пациента должно содержать от 2 до 100 символов");
    if (policyNumber_.size() != 16 || !std::all_of(policyNumber_.begin(), policyNumber_.end(), ::isdigit))
        throw std::invalid_argument("Номер полиса ОМС должен состоять ровно из 16 цифр");
    // Формат YYYY-MM-DD HH:MM (длина 16 символов, пробел на 10-й позиции, двоеточие на 13-й)
    if (dateTime_.size() != 16 || dateTime_[4] != '-' || dateTime_[7] != '-' ||
        dateTime_[10] != ' ' || dateTime_[13] != ':')
        throw std::invalid_argument("Дата и время должны быть в формате YYYY-MM-DD HH:MM");
}

void Appointment::cancel() {
    if (status_ == AppointmentStatus::Cancelled || status_ == AppointmentStatus::Completed)
        throw std::logic_error("Нельзя отменить уже отменённый или завершённый приём");
    status_ = AppointmentStatus::Cancelled;
}

std::string Appointment::statusString() const {
    switch (status_) {
        case AppointmentStatus::Scheduled: return "scheduled";
        case AppointmentStatus::Completed: return "completed";
        case AppointmentStatus::Cancelled: return "cancelled";
    }
    return "scheduled";
}

std::string Appointment::describe() const {
    return "Приём [" + id_ + "] врач=" + doctorId_ + ", пациент=" + patientName_ +
           " (полис " + policyNumber_ + "), время=" + dateTime_ + " [" + statusString() + "]";
}
