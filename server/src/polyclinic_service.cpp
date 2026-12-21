#include "polyclinic/polyclinic_service.h"
#include <stdexcept>
#include <utility>

PolyclinicService::PolyclinicService(IStaffRepository& staffRepo,
                                     IPatientRepository& patientRepo,
                                     IAppointmentRepository& appointmentRepo,
                                     std::shared_ptr<AuditLogger> logger)
    : staffRepo_(staffRepo),
      patientRepo_(patientRepo),
      appointmentRepo_(appointmentRepo),
      logger_(std::move(logger)) {
    if (!logger_) {
        throw std::invalid_argument("AuditLogger не может быть пустым");
    }
}

void PolyclinicService::registerStaff(std::unique_ptr<MedicalStaff> staff) {
    if (!staff) {
        throw std::invalid_argument("Не передан объект врача");
    }
    std::string info = staff->fullName() + " (" + staff->id() + ")";
    staffRepo_.add(std::move(staff));
    logger_->log("Добавлен врач: " + info);
}

void PolyclinicService::registerPatient(Patient patient) {
    std::string info = patient.fullName() + " (" + patient.id() + ")";
    patientRepo_.add(std::move(patient));
    logger_->log("Зарегистрирован пациент: " + info);
}

Appointment PolyclinicService::bookAppointment(const std::string& appointmentId,
                                               const std::string& doctorId,
                                               const std::string& patientId,
                                               const std::string& dateTime) {
    const MedicalStaff* doctor = staffRepo_.findById(doctorId);
    if (!doctor) {
        throw std::invalid_argument("Врач с ID '" + doctorId + "' не найден");
    }
    if (!doctor->isAvailable()) {
        throw std::logic_error("Запись к врачу '" + doctor->fullName() + "' закрыта");
    }
    if (!patientRepo_.findById(patientId).has_value()) {
        throw std::invalid_argument("Пациент с ID '" + patientId + "' не найден");
    }

    int activePatientAppointments = 0;
    for (const auto& existing : appointmentRepo_.getAll()) {
        if (existing.status() != AppointmentStatus::Scheduled) {
            continue;
        }
        if (existing.doctorId() == doctorId && existing.dateTime() == dateTime) {
            throw std::logic_error("Конфликт времени: у врача уже есть приём на " + dateTime);
        }
        if (existing.patientId() == patientId) {
            ++activePatientAppointments;
        }
    }

    if (activePatientAppointments >= 3) {
        throw std::logic_error("Лимит превышен: у пациента уже 3 активных приёма");
    }

    Appointment created(appointmentId, doctorId, patientId, dateTime);
    appointmentRepo_.add(created);
    logger_->log("Создан приём " + appointmentId + ": врач=" + doctorId +
                 ", пациент=" + patientId + ", время=" + dateTime);
    return created;
}

void PolyclinicService::cancelAppointment(const std::string& appointmentId) {
    auto found = appointmentRepo_.findById(appointmentId);
    if (!found.has_value()) {
        throw std::invalid_argument("Приём с ID '" + appointmentId + "' не найден");
    }
    found->cancel();
    appointmentRepo_.update(*found);
    logger_->log("Отменён приём " + appointmentId);
}

std::vector<const MedicalStaff*> PolyclinicService::listStaff() const {
    return staffRepo_.getAll();
}

std::vector<Patient> PolyclinicService::listPatients() const {
    return patientRepo_.getAll();
}

std::vector<Appointment> PolyclinicService::listAppointments() const {
    return appointmentRepo_.getAll();
}
