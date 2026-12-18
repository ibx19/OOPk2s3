#include "polyclinic/patient.h"
#include <stdexcept>
#include <utility>

Patient::Patient(std::string id, std::string fullName, std::string phone, int birthYear)
    : id_(std::move(id)),
      fullName_(std::move(fullName)),
      phone_(std::move(phone)),
      birthYear_(birthYear) {
    validate();
}

void Patient::validate() const {
    if (id_.empty())
        throw std::invalid_argument("ID пациента не задан");
    if (fullName_.size() < 2 || fullName_.size() > 200)
        throw std::invalid_argument("ФИО пациента должно содержать от 2 до 100 символов");
    if (phone_.empty())
        throw std::invalid_argument("Телефон пациента не задан");
    if (birthYear_ < 1900 || birthYear_ > 2026)
        throw std::invalid_argument("Некорректный год рождения пациента");
}

std::string Patient::describe() const {
    return fullName_ + " (" + std::to_string(birthYear_) + " г.р., тел.: " + phone_ + ")";
}