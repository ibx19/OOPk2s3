#include "polyclinic/doctor.h"
#include <iostream>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::vector<Doctor> staff;
    staff.emplace_back("doc-1", "Иванов Сергей Петрович", "Терапевт", 204, true);
    staff.emplace_back("doc-2", "Смирнова Анна Олеговна", "Невролог", 312, true);
    staff.emplace_back("doc-3", "Кузнецов Дмитрий Иванович", "Хирург", 105, true);
    staff.emplace_back("doc-4", "Попова Елена Викторовна", "Офтальмолог", 410, false);
    staff.emplace_back("doc-5", "Соколов Артём Андреевич", "Кардиолог", 501, true);

    std::cout << "=== Список врачей поликлиники ===\n";
    for (const auto& doc : staff) {
        std::cout << doc.describe() << '\n';
    }

    std::cout << "\nЗакрываем запись к врачу " << staff[0].fullName() << "...\n";
    staff[0].closeAppointmentSlot();
    std::cout << staff[0].describe() << '\n';

    std::cout << "\nПроверка инварианта (неверный кабинет 999):\n";
    try {
        Doctor invalid("doc-bad", "Тестов Тест", "Терапевт", 999, true);
    } catch (const std::invalid_argument& e) {
        std::cout << "Ожидаемая ошибка: " << e.what() << '\n';
    }

    return 0;
}
