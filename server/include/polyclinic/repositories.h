#pragma once
#include "polyclinic/appointment.h"
#include "polyclinic/medical_staff.h"
#include "polyclinic/patient.h"
#include "polyclinic/query_utils.h"
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

class IStaffRepository {
public:
    virtual ~IStaffRepository() = default;
    virtual void add(std::unique_ptr<MedicalStaff> staff) = 0;
    virtual const MedicalStaff* findById(const std::string& id) const = 0;
    virtual std::vector<const MedicalStaff*> getAll() const = 0;
    virtual bool removeById(const std::string& id) = 0;
};

class IPatientRepository {
public:
    virtual ~IPatientRepository() = default;
    virtual void add(Patient patient) = 0;
    virtual std::optional<Patient> findById(const std::string& id) const = 0;
    virtual std::vector<Patient> getAll() const = 0;
};

class IAppointmentRepository {
public:
    virtual ~IAppointmentRepository() = default;
    virtual void add(Appointment appointment) = 0;
    virtual std::optional<Appointment> findById(const std::string& id) const = 0;
    virtual std::vector<Appointment> getAll() const = 0;
    virtual bool update(const Appointment& appointment) = 0;
};

// Шаблонное хранилище для любых сущностей, удовлетворяющих концепту Identifiable
template <Identifiable T>
class InMemoryEntityStorage {
public:
    void addItem(T item) {
        if (findByIdIn(items_, item.id()) != nullptr) {
            throw std::logic_error("Запись с ID '" + item.id() + "' уже существует");
        }
        items_.push_back(std::move(item));
    }

    std::optional<T> findItem(const std::string& id) const {
        if (const T* ptr = findByIdIn(items_, id)) {
            return *ptr;
        }
        return std::nullopt;
    }

    std::vector<T> allItems() const {
        return items_;
    }

    bool updateItem(const T& updated) {
        for (auto& item : items_) {
            if (item.id() == updated.id()) {
                item = updated;
                return true;
            }
        }
        return false;
    }

private:
    std::vector<T> items_;
};

class InMemoryStaffRepository final : public IStaffRepository {
public:
    void add(std::unique_ptr<MedicalStaff> staff) override;
    const MedicalStaff* findById(const std::string& id) const override;
    std::vector<const MedicalStaff*> getAll() const override;
    bool removeById(const std::string& id) override;

private:
    std::vector<std::unique_ptr<MedicalStaff>> items_;
};

class InMemoryPatientRepository final : public IPatientRepository {
public:
    void add(Patient patient) override { storage_.addItem(std::move(patient)); }
    std::optional<Patient> findById(const std::string& id) const override { return storage_.findItem(id); }
    std::vector<Patient> getAll() const override { return storage_.allItems(); }

private:
    InMemoryEntityStorage<Patient> storage_;
};

class InMemoryAppointmentRepository final : public IAppointmentRepository {
public:
    void add(Appointment appointment) override { storage_.addItem(std::move(appointment)); }
    std::optional<Appointment> findById(const std::string& id) const override { return storage_.findItem(id); }
    std::vector<Appointment> getAll() const override { return storage_.allItems(); }
    bool update(const Appointment& appointment) override { return storage_.updateItem(appointment); }

private:
    InMemoryEntityStorage<Appointment> storage_;
};
