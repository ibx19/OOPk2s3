#include "polyclinic/polyclinic_service.h"
#include <iostream>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    // RAII: файл журнала откроется здесь и сам закроется при выходе из main()
    auto logger = std::make_shared<AuditLogger>("polyclinic_audit.log");

    InMemoryStaffRepository staffRepo;
    InMemoryPatientRepository patientRepo;
    InMemoryAppointmentRepository appRepo;

    PolyclinicService service(staffRepo, patientRepo, appRepo, logger);

    service.registerStaff(std::make_unique<Therapist>("doc-1", "Иванов Сергей Петрович", 204, 12));
    service.registerStaff(std::make_unique<Specialist>("doc-2", "Смирнова Анна Олеговна", "Невролог", 312));

    service.registerPatient(Patient("pat-1", "Козлов Алексей Викторович", "+375291112233", 1995));
    service.registerPatient(Patient("pat-2", "Морозова Ольга Сергеевна", "+375334445566", 1988));

    service.bookAppointment("app-1", "doc-1", "pat-1", "2026-12-22T10:00");
    service.bookAppointment("app-2", "doc-2", "pat-2", "2026-12-22T11:30");

    std::cout << "\n=== Проверка бизнес-правила (дубль времени у врача) ===\n";
    try {
        service.bookAppointment("app-3", "doc-1", "pat-2", "2026-12-22T10:00");
    } catch (const std::exception& e) {
        std::cout << "Ожидаемый отказ: " << e.what() << '\n';
    }

    std::cout << "\n=== Отмена приёма app-1 ===\n";
    service.cancelAppointment("app-1");

    std::cout << "\n=== Итоговый список приёмов ===\n";
    for (const auto& app : service.listAppointments()) {
        std::cout << " - " << app.describe() << '\n';
    }

    return 0;
}
