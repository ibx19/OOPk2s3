#include "polyclinic/exceptions.h"
#include "polyclinic/json_serializer.h"
#include "polyclinic/polyclinic_service.h"
#include "polyclinic/query_utils.h"
#include <httplib.h>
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

    // Начальные тестовые данные (seed), чтобы клиент сразу видел заполненную поликлинику
    service.registerStaff(std::make_unique<Therapist>("doc-1", "Иванов Сергей Петрович", 204, 12, true));
    service.registerStaff(std::make_unique<Specialist>("doc-2", "Смирнова Анна Олеговна", "Невролог", 312, true));
    service.registerStaff(std::make_unique<Diagnostician>("doc-3", "Кузнецов Дмитрий Иванович", "Врач УЗИ", 105, "УЗИ-сканер Mindray", true));
    service.registerStaff(std::make_unique<Specialist>("doc-4", "Попова Елена Викторовна", "Кардиолог", 410, false));

    service.registerPatient(Patient("pat-1", "Козлов Алексей Викторович", "+375291112233", 1995));
    service.registerPatient(Patient("pat-2", "Морозова Ольга Сергеевна", "+375334445566", 1988));

    service.bookAppointment("app-1", "doc-1", "pat-1", "2026-12-22T10:00");
    service.bookAppointment("app-2", "doc-2", "pat-2", "2026-12-22T11:30");

    httplib::Server svr;

    // CORS для взаимодействия с React-клиентом напарника
    svr.set_post_routing_handler([](const httplib::Request&, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PATCH, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
    });

    svr.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res) {
        res.status = 204;
    });

    // GET /api/health
    svr.Get("/api/health", [](const httplib::Request&, httplib::Response& res) {
        nlohmann::json body = {{"status", "ok"}, {"service", "polyclinic-server"}};
        res.set_content(body.dump(2), "application/json; charset=utf-8");
    });

    // GET /api/staff (поддержка ?role=... &available=true &sort=fullName|cabinet)
    svr.Get("/api/staff", [&service](const httplib::Request& req, httplib::Response& res) {
        auto list = service.listStaff();

        if (req.has_param("role")) {
            std::string roleFilter = req.get_param_value("role");
            list = filterItems(list, [&roleFilter](const MedicalStaff* s) {
                return s->role() == roleFilter;
            });
        }
        if (req.has_param("available")) {
            bool needAvailable = (req.get_param_value("available") == "true");
            list = filterItems(list, [needAvailable](const MedicalStaff* s) {
                return s->isAvailable() == needAvailable;
            });
        }
        if (req.has_param("sort")) {
            std::string sortBy = req.get_param_value("sort");
            if (sortBy == "cabinet") {
                list = sortItems(list, [](const MedicalStaff* a, const MedicalStaff* b) {
                    return a->cabinet() < b->cabinet();
                });
            } else {
                list = sortItems(list, [](const MedicalStaff* a, const MedicalStaff* b) {
                    return a->fullName() < b->fullName();
                });
            }
        }

        nlohmann::json arr = nlohmann::json::array();
        for (const auto* doc : list) {
            arr.push_back(toJson(*doc));
        }
        res.set_content(arr.dump(2), "application/json; charset=utf-8");
    });

    // GET /api/patients
    svr.Get("/api/patients", [&service](const httplib::Request&, httplib::Response& res) {
        nlohmann::json arr = nlohmann::json::array();
        for (const auto& pat : service.listPatients()) {
            arr.push_back(toJson(pat));
        }
        res.set_content(arr.dump(2), "application/json; charset=utf-8");
    });

    // GET /api/appointments
    svr.Get("/api/appointments", [&service](const httplib::Request&, httplib::Response& res) {
        nlohmann::json arr = nlohmann::json::array();
        for (const auto& app : service.listAppointments()) {
            arr.push_back(toJson(app));
        }
        res.set_content(arr.dump(2), "application/json; charset=utf-8");
    });

    std::cout << "\nHTTP-сервер поликлиники запущен: http://localhost:8080\n";
    std::cout << "Проверь в браузере: http://localhost:8080/api/staff\n";
    svr.listen("0.0.0.0", 8080);

    return 0;
}
