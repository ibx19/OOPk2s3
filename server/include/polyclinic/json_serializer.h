#pragma once
#include "polyclinic/appointment.h"
#include "polyclinic/medical_staff.h"
#include "polyclinic/patient.h"
#include <nlohmann/json.hpp>

inline nlohmann::json toJson(const MedicalStaff& staff) {
    nlohmann::json j = {
        {"id", staff.id()},
        {"role", staff.role()},
        {"fullName", staff.fullName()},
        {"specialty", staff.specialty()},
        {"cabinet", staff.cabinet()},
        {"isAvailable", staff.isAvailable()}
    };

    if (const auto* therapist = dynamic_cast<const Therapist*>(&staff)) {
        j["district"] = therapist->district();
    } else if (const auto* diagnostician = dynamic_cast<const Diagnostician*>(&staff)) {
        j["equipment"] = diagnostician->equipment();
    }

    return j;
}

inline nlohmann::json toJson(const Patient& patient) {
    return {
        {"id", patient.id()},
        {"fullName", patient.fullName()},
        {"phone", patient.phone()},
        {"birthYear", patient.birthYear()}
    };
}

inline nlohmann::json toJson(const Appointment& app) {
    return {
        {"id", app.id()},
        {"doctorId", app.doctorId()},
        {"patientId", app.patientId()},
        {"dateTime", app.dateTime()},
        {"status", app.status() == AppointmentStatus::Scheduled ? "scheduled" : "cancelled"}
    };
}
