#include "AuditLogger.h"
#include <iostream>

void AuditLogger::log(const std::string& message) {
    logs.push_back(message);
}

void AuditLogger::showLogs() const {
    std::cout << "\n--- Audit Logs ---\n";

    if (logs.empty()) {
        std::cout << "(No audit logs recorded)\n";
        return;
    }

    for (const std::string& entry : logs) {
        std::cout << entry << "\n";
    }
}

const std::vector<std::string>& AuditLogger::getLogs() const {
    return logs;
}

void AuditLogger::setLogs(const std::vector<std::string>& loadedLogs) {
    logs = loadedLogs;
}
