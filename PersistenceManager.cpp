#include "PersistenceManager.h"
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
    std::string permissionToToken(Permission perm) {
        switch (perm) {
            case Permission::Read: return "READ";
            case Permission::Write: return "WRITE";
            case Permission::Execute: return "EXECUTE";
            default: return "UNKNOWN";
        }
    }

    bool tokenToPermission(const std::string& token, Permission& outPerm) {
        if (token == "READ") {
            outPerm = Permission::Read;
            return true;
        }
        if (token == "WRITE") {
            outPerm = Permission::Write;
            return true;
        }
        if (token == "EXECUTE") {
            outPerm = Permission::Execute;
            return true;
        }
        return false;
    }
}

PersistenceManager::PersistenceManager(const std::string& filePath)
    : storageFilePath(filePath) {}

bool PersistenceManager::saveState(
    const std::set<std::string>& usernames,
    const std::map<std::string, std::map<std::string, std::set<Permission>>>& filePermissions,
    const std::vector<std::string>& auditLogs
) const {
    std::ofstream out(storageFilePath);
    if (!out.is_open()) {
        std::cerr << "Error: Could not open state file for writing: " << storageFilePath << "\n";
        return false;
    }

    out << "[USERS]\n";
    for (const auto& user : usernames) {
        out << user << "\n";
    }

    out << "[FILES]\n";
    for (const auto& fileEntry : filePermissions) {
        const std::string& filename = fileEntry.first;
        for (const auto& userPermEntry : fileEntry.second) {
            const std::string& username = userPermEntry.first;
            for (Permission perm : userPermEntry.second) {
                out << filename << "|" << username << "|" << permissionToToken(perm) << "\n";
            }
        }
    }

    out << "[LOGS]\n";
    for (const auto& logEntry : auditLogs) {
        out << logEntry << "\n";
    }

    return true;
}

bool PersistenceManager::loadState(
    std::set<std::string>& usernames,
    std::map<std::string, std::map<std::string, std::set<Permission>>>& filePermissions,
    std::vector<std::string>& auditLogs
) const {
    std::ifstream in(storageFilePath);
    if (!in.is_open()) {
        return false;
    }

    usernames.clear();
    filePermissions.clear();
    auditLogs.clear();

    std::string section;
    std::string line;

    while (std::getline(in, line)) {
        if (line == "[USERS]" || line == "[FILES]" || line == "[LOGS]") {
            section = line;
            continue;
        }
        if (line.empty()) {
            continue;
        }

        if (section == "[USERS]") {
            usernames.insert(line);
        }
        else if (section == "[FILES]") {
            std::stringstream ss(line);
            std::string filename, username, permToken;
            if (std::getline(ss, filename, '|') &&
                std::getline(ss, username, '|') &&
                std::getline(ss, permToken)) {
                Permission perm;
                if (tokenToPermission(permToken, perm)) {
                    filePermissions[filename][username].insert(perm);
                }
            }
        }
        else if (section == "[LOGS]") {
            auditLogs.push_back(line);
        }
    }

    return true;
}
