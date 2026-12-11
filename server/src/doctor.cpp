#include "polyclinic/doctor.h"
#include <stdexcept>
#include <utility>

Doctor::Doctor(std::string id, std::string fullName, std::string specialty,
               int cabinet, bool isAvailable)
    : id_(std::move(id)),
      fullName_(std::move(fullName)),
      specialty_(std::move(specialty)),
      cabinet_(cabinet),
      isAvailable_(isAvailable) {
    validate();
}

void Doctor::validate() const {
    if (id_.empty())
        throw std::invalid_argument("ID врача не задан");
    if (fullName_.size() < 2 || fullName_.size() > 200)
        throw std::invalid_argument("ФИО должно содержать от 2 до 100 символов");
    if (specialty_.empty())
        throw std::invalid_argument("Специализация не задана");
    if (cabinet_ < 100 || cabinet_ > 599)
        throw std::invalid_argument("Номер кабинета должен быть от 100 до 599");
}

void Doctor::closeAppointmentSlot() {
    if (!isAvailable_)
        throw std::logic_error("Запись к врачу уже закрыта");
    isAvailable_ = false;
}

void Doctor::openAppointmentSlot() {
    if (isAvailable_)
        throw std::logic_error("Запись к врачу уже открыта");
    isAvailable_ = true;
}

std::string Doctor::describe() const {
    return fullName_ + " — " + specialty_ + ", каб. " + std::to_string(cabinet_) +
           (isAvailable_ ? " [запись открыта]" : " [запись закрыта]");
}
