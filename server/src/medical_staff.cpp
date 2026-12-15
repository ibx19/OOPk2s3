#include "polyclinic/medical_staff.h"
#include <stdexcept>
#include <utility>

MedicalStaff::MedicalStaff(std::string id, std::string fullName, std::string specialty,
                           int cabinet, bool isAvailable)
    : id_(std::move(id)),
      fullName_(std::move(fullName)),
      specialty_(std::move(specialty)),
      cabinet_(cabinet),
      isAvailable_(isAvailable) {
    validate();
}

void MedicalStaff::validate() const {
    if (id_.empty())
        throw std::invalid_argument("ID врача не задан");
    if (fullName_.size() < 2 || fullName_.size() > 200)
        throw std::invalid_argument("ФИО должно содержать от 2 до 100 символов");
    if (specialty_.empty())
        throw std::invalid_argument("Специализация не задана");
    if (cabinet_ < 100 || cabinet_ > 599)
        throw std::invalid_argument("Номер кабинета должен быть от 100 до 599");
}

void MedicalStaff::closeAppointmentSlot() {
    if (!isAvailable_)
        throw std::logic_error("Запись к врачу уже закрыта");
    isAvailable_ = false;
}

void MedicalStaff::openAppointmentSlot() {
    if (isAvailable_)
        throw std::logic_error("Запись к врачу уже открыта");
    isAvailable_ = true;
}

std::string MedicalStaff::describe() const {
    return fullName_ + " (" + specialty_ + ", каб. " + std::to_string(cabinet_) +
           ", приём " + std::to_string(appointmentDurationMinutes()) + " мин)" +
           (isAvailable_ ? " [открыт]" : " [закрыт]");
}

Therapist::Therapist(std::string id, std::string fullName, int cabinet,
                     int district, bool isAvailable)
    : MedicalStaff(std::move(id), std::move(fullName), "Терапевт", cabinet, isAvailable),
      district_(district) {
    if (district_ <= 0)
        throw std::invalid_argument("Номер участка должен быть положительным");
}

std::string Therapist::describe() const {
    return "[Терапевт | Участок №" + std::to_string(district_) + "] " +
           MedicalStaff::describe();
}

Specialist::Specialist(std::string id, std::string fullName, std::string specialty,
                       int cabinet, bool isAvailable)
    : MedicalStaff(std::move(id), std::move(fullName), std::move(specialty), cabinet, isAvailable) {}

std::string Specialist::describe() const {
    return "[Специалист] " + MedicalStaff::describe();
}

Diagnostician::Diagnostician(std::string id, std::string fullName, std::string specialty,
                             int cabinet, std::string equipment, bool isAvailable)
    : MedicalStaff(std::move(id), std::move(fullName), std::move(specialty), cabinet, isAvailable),
      equipment_(std::move(equipment)) {
    if (equipment_.empty())
        throw std::invalid_argument("Тип диагностического оборудования не задан");
}

std::string Diagnostician::describe() const {
    return "[Диагност | Аппарат: " + equipment_ + "] " +
           MedicalStaff::describe();
}
