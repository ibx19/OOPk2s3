#include "polyclinic/exceptions.h"
#include "polyclinic/json_serializer.h"
#include "polyclinic/query_utils.h"
#include "polyclinic/repositories.h"
#include <httplib.h>
#include <iostream>
#include <memory>
#include <string>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

template <typename Handler>
void handleJson(httplib::Response& res, Handler&& fn) {
    try {
        fn();
    } catch (const PolyclinicException& e) {
        res.status = e.httpStatus();
        nlohmann::json err = {{"code", e.errorCode()}, {"message", e.what()}};
        res.set_content(err.dump(2), "application/json; charset=utf-8");
    } catch (const nlohmann::json::exception& e) {
        res.status = 400;
        nlohmann::json err = {{"code", "VALIDATION"}, {"message", std::string("Некорректный JSON: ") + e.what()}};
        res.set_content(err.dump(2), "application/json; charset=utf-8");
    } catch (const std::invalid_argument& e) {
        res.status = 400;
        nlohmann::json err = {{"code", "VALIDATION"}, {"message", e.what()}};
        res.set_content(err.dump(2), "application/json; charset=utf-8");
    } catch (const std::logic_error& e) {
        res.status = 409;
        nlohmann::json err = {{"code", "CONFLICT"}, {"message", e.what()}};
        res.set_content(err.dump(2), "application/json; charset=utf-8");
    } catch (const std::exception& e) {
        res.status = 500;
        nlohmann::json err = {{"code", "INTERNAL"}, {"message", e.what()}};
        res.set_content(err.dump(2), "application/json; charset=utf-8");
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    InMemoryStaffRepository staffRepo;
    InMemoryAppointmentRepository appRepo;

    // Seed-данные строго по формату api_9.md
    staffRepo.add(std::make_unique<Therapist>("doc-1", "Иванов Сергей Петрович", 204, 4, true));
    staffRepo.add(std::make_unique<Specialist>("doc-2", "Смирнова Анна Олеговна", "Невролог", 312, true));
    staffRepo.add(std::make_unique<Diagnostician>("doc-3", "Кузнецов Дмитрий Иванович", "Диагност", 105, "УЗИ-сканер Mindray", true));
    staffRepo.add(std::make_unique<Specialist>("doc-4", "Попова Елена Викторовна", "Кардиолог", 410, false));

    appRepo.add(Appointment("app-101", "doc-1", "Козлов Дмитрий Игоревич", "1234567890123456", "2026-12-15 10:30"));
    appRepo.add(Appointment("app-102", "doc-2", "Морозова Ольга Сергеевна", "6543210987654321", "2026-12-15 11:00"));

    int idCounter = 102;
    auto nextId = [&idCounter](const std::string& prefix) {
        return prefix + "-" + std::to_string(++idCounter);
    };

    httplib::Server svr;

    svr.set_post_routing_handler([](const httplib::Request&, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PATCH, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
    });

    svr.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res) {
        res.status = 204;
    });

    svr.Get("/api/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(R"({"status":"ok"})", "application/json; charset=utf-8");
    });

    // GET /api/staff (сортировка по контракту: fullName по возрастанию, затем cabinet по возрастанию)
    svr.Get("/api/staff", [&staffRepo](const httplib::Request& req, httplib::Response& res) {
        handleJson(res, [&]() {
            auto list = staffRepo.getAll();
            if (req.has_param("type")) {
                std::string typeFilter = req.get_param_value("type");
                list = filterItems(list, [&typeFilter](const MedicalStaff* s) { return s->role() == typeFilter; });
            }
            list = sortItems(list, [](const MedicalStaff* a, const MedicalStaff* b) {
                if (a->fullName() != b->fullName()) return a->fullName() < b->fullName();
                return a->cabinet() < b->cabinet();
            });
            nlohmann::json arr = nlohmann::json::array();
            for (const auto* doc : list) arr.push_back(toJson(*doc));
            res.set_content(arr.dump(2), "application/json; charset=utf-8");
        });
    });

    // GET /api/staff/{id}
    svr.Get(R"(/api/staff/([^/]+))", [&staffRepo](const httplib::Request& req, httplib::Response& res) {
        handleJson(res, [&]() {
            std::string id = req.matches[1];
            const auto* doc = staffRepo.findById(id);
            if (!doc) throw NotFoundException("Врач не найден: " + id);
            res.set_content(toJson(*doc).dump(2), "application/json; charset=utf-8");
        });
    });

    // POST /api/staff
    svr.Post("/api/staff", [&staffRepo, &nextId](const httplib::Request& req, httplib::Response& res) {
        handleJson(res, [&]() {
            auto body = nlohmann::json::parse(req.body);
            std::string id = nextId("doc");
            std::string type = body.at("type").get<std::string>();
            std::string fullName = body.at("fullName").get<std::string>();
            int cabinet = body.at("cabinet").get<int>();
            bool isAvailable = body.value("isAvailable", true);

            std::unique_ptr<MedicalStaff> created;
            if (type == "therapist") {
                int districtNum = 1;
                if (body.contains("district")) {
                    if (body["district"].is_number_integer()) {
                        districtNum = body["district"].get<int>();
                    } else if (body["district"].is_string()) {
                        std::string s = body["district"].get<std::string>();
                        std::string digits;
                        for (char c : s) if (std::isdigit(static_cast<unsigned char>(c))) digits += c;
                        if (!digits.empty()) districtNum = std::stoi(digits);
                    }
                }
                created = std::make_unique<Therapist>(id, fullName, cabinet, districtNum, isAvailable);
            } else if (type == "specialist") {
                std::string specialty = body.at("specialty").get<std::string>();
                created = std::make_unique<Specialist>(id, fullName, specialty, cabinet, isAvailable);
            } else if (type == "diagnostician") {
                std::string equipment = body.at("equipment").get<std::string>();
                created = std::make_unique<Diagnostician>(id, fullName, "Диагност", cabinet, equipment, isAvailable);
            } else {
                throw ValidationException("Неизвестный тип врача type: " + type);
            }

            nlohmann::json out = toJson(*created);
            staffRepo.add(std::move(created));
            res.status = 201;
            res.set_header("Location", "/api/staff/" + id);
            res.set_content(out.dump(2), "application/json; charset=utf-8");
        });
    });

    // PATCH /api/staff/{id}
    svr.Patch(R"(/api/staff/([^/]+))", [&staffRepo](const httplib::Request& req, httplib::Response& res) {
        handleJson(res, [&]() {
            std::string id = req.matches[1];
            auto* doc = const_cast<MedicalStaff*>(staffRepo.findById(id));
            if (!doc) throw NotFoundException("Врач не найден: " + id);

            auto body = nlohmann::json::parse(req.body);
            if (body.contains("isAvailable")) {
                bool target = body["isAvailable"].get<bool>();
                if (target && !doc->isAvailable()) doc->openAppointmentSlot();
                else if (!target && doc->isAvailable()) doc->closeAppointmentSlot();
            }
            res.set_content(toJson(*doc).dump(2), "application/json; charset=utf-8");
        });
    });

    // DELETE /api/staff/{id}
    svr.Delete(R"(/api/staff/([^/]+))", [&staffRepo, &appRepo](const httplib::Request& req, httplib::Response& res) {
        handleJson(res, [&]() {
            std::string id = req.matches[1];
            if (!staffRepo.findById(id)) throw NotFoundException("Врач не найден: " + id);
            for (const auto& app : appRepo.getAll()) {
                if (app.doctorId() == id && app.status() == AppointmentStatus::Scheduled) {
                    throw ConflictException("Нельзя удалить врача с активными приёмами");
                }
            }
            staffRepo.removeById(id);
            res.status = 204;
        });
    });

    // GET /api/appointments
    svr.Get("/api/appointments", [&appRepo](const httplib::Request&, httplib::Response& res) {
        handleJson(res, [&]() {
            auto list = sortItems(appRepo.getAll(), [](const Appointment& a, const Appointment& b) {
                return a.dateTime() < b.dateTime();
            });
            nlohmann::json arr = nlohmann::json::array();
            for (const auto& app : list) arr.push_back(toJson(app));
            res.set_content(arr.dump(2), "application/json; charset=utf-8");
        });
    });

    // POST /api/appointments
    svr.Post("/api/appointments", [&staffRepo, &appRepo, &nextId](const httplib::Request& req, httplib::Response& res) {
        handleJson(res, [&]() {
            auto body = nlohmann::json::parse(req.body);
            std::string id = nextId("app");
            std::string doctorId = body.at("doctorId").get<std::string>();
            std::string patientName = body.at("patientName").get<std::string>();
            std::string policyNumber = body.at("policyNumber").get<std::string>();
            std::string dateTime = body.at("dateTime").get<std::string>();

            const auto* doc = staffRepo.findById(doctorId);
            if (!doc) throw NotFoundException("Врач не найден: " + doctorId);
            if (!doc->isAvailable()) throw ConflictException("Запись к врачу закрыта");

            int activeByPolicy = 0;
            for (const auto& existing : appRepo.getAll()) {
                if (existing.status() != AppointmentStatus::Scheduled) continue;
                if (existing.doctorId() == doctorId && existing.dateTime() == dateTime) {
throw ConflictException("Врач уже занят на указанное время: " + dateTime);
}
if (existing.policyNumber() == policyNumber) {
++activeByPolicy;
}
}
if (activeByPolicy >= 3) {
throw ConflictException("Превышен лимит в 3 активных записи на один полис ОМС");
}
Appointment created(id, doctorId, patientName, policyNumber, dateTime);
appRepo.add(created);
res.status = 201;
res.set_header("Location", "/api/appointments/" + id);
res.set_content(toJson(created).dump(2), "application/json; charset=utf-8");
});
});
// POST /api/appointments/{id}/cancel
    // POST /api/appointments/{id}/cancel
    svr.Post(R"(/api/appointments/([^/]+)/cancel)", [&appRepo](const httplib::Request& req, httplib::Response& res) {
        handleJson(res, [&]() {
            std::string id = req.matches[1];
            auto found = appRepo.findById(id);
            if (!found.has_value()) throw NotFoundException("Приём не найден: " + id);
            found->cancel();
            appRepo.update(*found);
            res.set_content(toJson(*found).dump(2), "application/json; charset=utf-8");
        });
    });

    int port = 8080;
    if (const char* envPort = std::getenv("PORT")) {
        port = std::stoi(envPort);
    }

    std::cout << "\nHTTP-сервер поликлиники запущен на 0.0.0.0:" << port << "\n";
    svr.listen("0.0.0.0", port);
return 0;
}