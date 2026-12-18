#include "polyclinic/repositories.h"
#include <iostream>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#endif

void printSummary(const IStaffRepository& staffRepo,
                  const IPatientRepository& patientRepo,
                  const IAppointmentRepository& appRepo) {
    std::cout << "=== Врачи в хранилище ===\n";
    for (const auto* doc : staffRepo.getAll()) {
        std::cout << " - " << doc->describe() << '\n';
    }

    std::cout << "\n=== Пациенты в хранилище ===\n";
    for (const auto& pat : patientRepo.getAll()) {
        std::cout << " - " << pat.describe() << '\n';
    }

    std::cout << "\n=== Записи на приём ===\n";
    for (const auto& app : appRepo.getAll()) {
        std::cout << " - " << app.describe() << '\n';
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    InMemoryStaffRepository staffRepo;
    InMemoryPatientRepository patientRepo;
    InMemoryAppointmentRepository appRepo;

    staffRepo.add(std::make_unique<Therapist>("doc-1", "Иванов Сергей Петрович", 204, 12));
    staffRepo.add(std::make_unique<Specialist>("doc-2", "Смирнова Анна Олеговна", "Невролог", 312));

    patientRepo.add(Patient("pat-1", "Козлов Алексей Викторович", "+375291112233", 1995));
    patientRepo.add(Patient("pat-2", "Морозова Ольга Сергеевна", "+375334445566", 1988));

    appRepo.add(Appointment("app-1", "doc-1", "pat-1", "2026-12-20T10:00"));
    appRepo.add(Appointment("app-2", "doc-2", "pat-2", "2026-12-20T11:30"));

    printSummary(staffRepo, patientRepo, appRepo);

    std::cout << "\nПоиск врача doc-2: ";
    if (const auto* found = staffRepo.findById("doc-2")) {
        std::cout << found->fullName() << " (" << found->specialty() << ")\n";
    }

    return 0;
}