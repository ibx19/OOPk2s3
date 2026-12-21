#pragma once
#include <fstream>
#include <string>

class AuditLogger {
public:
    explicit AuditLogger(const std::string& filePath);
    ~AuditLogger();

    AuditLogger(const AuditLogger&) = delete;
    AuditLogger& operator=(const AuditLogger&) = delete;

    void log(const std::string& message);

private:
    std::ofstream file_;
};
