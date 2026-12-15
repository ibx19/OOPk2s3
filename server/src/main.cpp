#include "polyclinic/medical_staff.h"
#include <iostream>
#include <memory>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::vector<std::unique_ptr<MedicalStaff>> staff;
    staff.push_back(std::make_unique<Therapist>(
        "doc-1", "Иванов Сергей Петрович", 204, 12, true));
    staff.push_back(std::make_unique<Specialist>(
        "doc-2", "Смирнова Анна Олеговна", "Невролог", 312, true));
    staff.push_back(std::make_unique<Diagnostician>(
        "doc-3", "Кузнецов Дмитрий Иванович", "Врач УЗИ", 105, "УЗИ-сканер Mindray", true));
    staff.push_back(std::make_unique<Specialist>(
        "doc-4", "Попова Елена Викторовна", "Кардиолог", 410, false));

    std::cout << "=== Полиморфный список персонала поликлиники ===\n";
    int totalMinutes = 0;
    for (const auto& person : staff) {
        std::cout << person->describe() << " -> role=" << person->role() << '\n';
        totalMinutes += person->appointmentDurationMinutes();
    }

    std::cout << "\nСуммарное время одного слота на каждого врача: "
              << totalMinutes << " мин.\n";

    return 0;
}
