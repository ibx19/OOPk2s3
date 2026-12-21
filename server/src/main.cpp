#include "polyclinic/polyclinic_service.h"
#include "polyclinic/query_utils.h"
#include <iostream>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    auto logger = std::make_shared<AuditLogger>("polyclinic_audit.log");

    InMemoryStaffRepository staffRepo;
    InMemoryPatientRepository patientRepo;
    InMemoryAppointmentRepository appRepo;

    PolyclinicService service(staffRepo, patientRepo, appRepo, logger);

    service.registerStaff(std::make_unique<Therapist>("doc-1", "Иванов Сергей Петрович", 204, 12));
    service.registerStaff(std::make_unique<Specialist>("doc-2", "Смирнова Анна Олеговна", "Невролог", 312));
    service.registerStaff(std::make_unique<Diagnostician>("doc-3", "Кузнецов Дмитрий Иванович", "Врач УЗИ", 105, "Mindray"));

    service.registerPatient(Patient("pat-1", "Яковлев Максим Олегович", "+375291112233", 1995));
    service.registerPatient(Patient("pat-2", "Абрамова Елена Викторовна", "+375334445566", 1988));
    service.registerPatient(Patient("pat-3", "Борисов Иван Сергеевич", "+375447778899", 2001));

    service.bookAppointment("app-1", "doc-1", "pat-1", "2026-12-22T10:00");
    service.bookAppointment("app-2", "doc-2", "pat-2", "2026-12-22T11:30");
    service.bookAppointment("app-3", "doc-3", "pat-3", "2026-12-22T14:00");
    service.cancelAppointment("app-1");

    auto sortedPatients = sortItems(service.listPatients(), [](const Patient& a, const Patient& b) {
        return a.fullName() < b.fullName();
    });

    std::cout << "\n=== Пациенты (шаблонная сортировка по ФИО) ===\n";
    for (const auto& p : sortedPatients) {
        std::cout << " - " << p.describe() << '\n';
    }

    auto activeApps = filterItems(service.listAppointments(), [](const Appointment& a) {
        return a.status() == AppointmentStatus::Scheduled;
    });

    std::cout << "\n=== Только активные приёмы (шаблонная фильтрация) ===\n";
    for (const auto& a : activeApps) {
        std::cout << " - " << a.describe() << '\n';
    }

    return 0;
}