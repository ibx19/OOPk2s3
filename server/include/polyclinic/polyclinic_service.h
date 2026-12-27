#pragma once
#include "polyclinic/audit_logger.h"
#include "polyclinic/repositories.h"
#include <memory>
#include <string>
#include <vector>

class PolyclinicService {
public:
    PolyclinicService(IStaffRepository& staffRepo,
                      IPatientRepository& patientRepo,
                      IAppointmentRepository& appointmentRepo,
                      std::shared_ptr<AuditLogger> logger);

    void registerStaff(std::unique_ptr<MedicalStaff> staff);
    void setStaffAvailability(const std::string& doctorId, bool isAvailable);
    void removeStaff(const std::string& doctorId);

    void registerPatient(Patient patient);
    Appointment bookAppointment(const std::string& appointmentId,
                                const std::string& doctorId,
                                const std::string& patientId,
                                const std::string& dateTime);
    void cancelAppointment(const std::string& appointmentId);

    const MedicalStaff* getStaffById(const std::string& id) const;
    std::vector<const MedicalStaff*> listStaff() const;
    std::vector<Patient> listPatients() const;
    std::vector<Appointment> listAppointments() const;

private:
    IStaffRepository& staffRepo_;
    IPatientRepository& patientRepo_;
    IAppointmentRepository& appointmentRepo_;
    std::shared_ptr<AuditLogger> logger_;
};
