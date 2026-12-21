#include "polyclinic/exceptions.h"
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

    auto logger = std::make_shared<AuditLogger>("polyclinic_audit.log");

    InMemoryStaffRepository staffRepo;
    InMemoryPatientRepository patientRepo;
    InMemoryAppointmentRepository appRepo;

    PolyclinicService service(staffRepo, patientRepo, appRepo, logger);

    service.registerStaff(std::make_unique<Therapist>("doc-1", "Иванов Сергей Петрович", 204, 12));
    service.registerPatient(Patient("pat-1", "Козлов Алексей Викторович", "+375291112233", 1995));
    service.bookAppointment("app-1", "doc-1", "pat-1", "2026-12-22T10:00");

    std::cout << "\n=== Тест 1: Ошибка валидации (400 VALIDATION) ===\n";
    try {
        service.bookAppointment("", "doc-1", "pat-1", "2026-12-22T11:00");
    } catch (const PolyclinicException& e) {
        std::cout << "HTTP " << e.httpStatus() << " [" << e.errorCode() << "]: " << e.what() << '\n';
    }

    std::cout << "\n=== Тест 2: Объект не найден (404 NOT_FOUND) ===\n";
    try {
        service.bookAppointment("app-2", "doc-999", "pat-1", "2026-12-22T11:00");
    } catch (const PolyclinicException& e) {
        std::cout << "HTTP " << e.httpStatus() << " [" << e.errorCode() << "]: " << e.what() << '\n';
    }

    std::cout << "\n=== Тест 3: Конфликт расписания (409 CONFLICT) ===\n";
    try {
        service.bookAppointment("app-3", "doc-1", "pat-1", "2026-12-22T10:00");
    } catch (const PolyclinicException& e) {
        std::cout << "HTTP " << e.httpStatus() << " [" << e.errorCode() << "]: " << e.what() << '\n';
    }

    return 0;
}
