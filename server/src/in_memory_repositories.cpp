#include "polyclinic/repositories.h"
#include <algorithm>
#include <stdexcept>

void InMemoryStaffRepository::add(std::unique_ptr<MedicalStaff> staff) {
    if (!staff)
        throw std::invalid_argument("Нельзя добавить пустой указатель на врача");
    if (findById(staff->id()) != nullptr)
        throw std::logic_error("Врач с таким ID уже существует");
    items_.push_back(std::move(staff));
}

const MedicalStaff* InMemoryStaffRepository::findById(const std::string& id) const {
    for (const auto& item : items_) {
        if (item->id() == id)
            return item.get();
    }
    return nullptr;
}

std::vector<const MedicalStaff*> InMemoryStaffRepository::getAll() const {
    std::vector<const MedicalStaff*> result;
    result.reserve(items_.size());
    for (const auto& item : items_) {
        result.push_back(item.get());
    }
    return result;
}

bool InMemoryStaffRepository::removeById(const std::string& id) {
    auto it = std::remove_if(items_.begin(), items_.end(),
                             [&id](const auto& item) { return item->id() == id; });
    if (it == items_.end())
        return false;
    items_.erase(it, items_.end());
    return true;
}

void InMemoryPatientRepository::add(Patient patient) {
    if (findById(patient.id()).has_value())
        throw std::logic_error("Пациент с таким ID уже существует");
    items_.push_back(std::move(patient));
}

std::optional<Patient> InMemoryPatientRepository::findById(const std::string& id) const {
    for (const auto& item : items_) {
        if (item.id() == id)
            return item;
    }
    return std::nullopt;
}

std::vector<Patient> InMemoryPatientRepository::getAll() const {
    return items_;
}

void InMemoryAppointmentRepository::add(Appointment appointment) {
    if (findById(appointment.id()).has_value())
        throw std::logic_error("Приём с таким ID уже существует");
    items_.push_back(std::move(appointment));
}

std::optional<Appointment> InMemoryAppointmentRepository::findById(const std::string& id) const {
    for (const auto& item : items_) {
        if (item.id() == id)
            return item;
    }
    return std::nullopt;
}

std::vector<Appointment> InMemoryAppointmentRepository::getAll() const {
    return items_;
}

bool InMemoryAppointmentRepository::update(const Appointment& appointment) {
    for (auto& item : items_) {
        if (item.id() == appointment.id()) {
            item = appointment;
            return true;
        }
    }
    return false;
}