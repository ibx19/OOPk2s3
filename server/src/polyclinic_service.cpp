#include "polyclinic/polyclinic_service.h"
#include "polyclinic/exceptions.h"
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
        throw ValidationException("AuditLogger не может быть пустым");
    }
}

void PolyclinicService::registerStaff(std::unique_ptr<MedicalStaff> staff) {
    if (!staff) {
        throw ValidationException("Не передан объект врача");
    }
    std::string info = staff->fullName() + " (" + staff->id() + ")";
    try {
        staffRepo_.add(std::move(staff));
    } catch (const std::logic_error& e) {
        throw ConflictException(e.what());
    }
    logger_->log("Добавлен врач: " + info);
}

void PolyclinicService::registerPatient(Patient patient) {
    std::string info = patient.fullName() + " (" + patient.id() + ")";
    try {
        patientRepo_.add(std::move(patient));
    } catch (const std::logic_error& e) {
        throw ConflictException(e.what());
    }
    logger_->log("Зарегистрирован пациент: " + info);
}

Appointment PolyclinicService::bookAppointment(const std::string& appointmentId,
                                               const std::string& doctorId,
                                               const std::string& patientId,
                                               const std::string& dateTime) {
    const MedicalStaff* doctor = staffRepo_.findById(doctorId);
    if (!doctor) {
        throw NotFoundException("Врач с ID '" + doctorId + "' не найден");
    }
    if (!doctor->isAvailable()) {
        throw ConflictException("Запись к врачу '" + doctor->fullName() + "' закрыта");
    }
    if (!patientRepo_.findById(patientId).has_value()) {
        throw NotFoundException("Пациент с ID '" + patientId + "' не найден");
    }

    int activePatientAppointments = 0;
    for (const auto& existing : appointmentRepo_.getAll()) {
        if (existing.status() != AppointmentStatus::Scheduled) {
            continue;
        }
        if (existing.doctorId() == doctorId && existing.dateTime() == dateTime) {
            throw ConflictException("Конфликт времени: у врача уже есть приём на " + dateTime);
        }
        if (existing.patientId() == patientId) {
            ++activePatientAppointments;
        }
    }

    if (activePatientAppointments >= 3) {
        throw ConflictException("Лимит превышен: у пациента уже 3 активных приёма");
    }

    try {
        Appointment created(appointmentId, doctorId, patientId, dateTime);
        appointmentRepo_.add(created);
        logger_->log("Создан приём " + appointmentId + ": врач=" + doctorId +
                     ", пациент=" + patientId + ", время=" + dateTime);
        return created;
    } catch (const std::invalid_argument& e) {
        throw ValidationException(e.what());
    } catch (const std::logic_error& e) {
        throw ConflictException(e.what());
    }
}

void PolyclinicService::cancelAppointment(const std::string& appointmentId) {
    auto found = appointmentRepo_.findById(appointmentId);
    if (!found.has_value()) {
        throw NotFoundException("Приём с ID '" + appointmentId + "' не найден");
    }
    try {
        found->cancel();
    } catch (const std::logic_error& e) {
        throw ConflictException(e.what());
    }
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
