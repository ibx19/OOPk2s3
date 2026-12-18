#pragma once
#include "polyclinic/medical_staff.h"
#include "polyclinic/patient.h"
#include "polyclinic/appointment.h"
#include <memory>
#include <optional>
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
    void add(Patient patient) override;
    std::optional<Patient> findById(const std::string& id) const override;
    std::vector<Patient> getAll() const override;

private:
    std::vector<Patient> items_;
};

class InMemoryAppointmentRepository final : public IAppointmentRepository {
public:
    void add(Appointment appointment) override;
    std::optional<Appointment> findById(const std::string& id) const override;
    std::vector<Appointment> getAll() const override;
    bool update(const Appointment& appointment) override;

private:
    std::vector<Appointment> items_;
};