#include "polyclinic/audit_logger.h"
#include <iostream>
#include <stdexcept>

AuditLogger::AuditLogger(const std::string& filePath)
    : file_(filePath, std::ios::app) {
    if (!file_.is_open()) {
        throw std::runtime_error("Не удалось открыть файл журнала: " + filePath);
    }
    log("=== Сессия поликлиники запущена ===");
}

AuditLogger::~AuditLogger() {
    if (file_.is_open()) {
        file_ << "=== Сессия поликлиники завершена (RAII) ===\n";
        file_.close();
    }
}

void AuditLogger::log(const std::string& message) {
    if (file_.is_open()) {
        file_ << message << '\n';
        file_.flush();
    }
    std::cout << "[LOG] " << message << '\n';
}
