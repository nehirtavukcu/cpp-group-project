#include "ACLManager.h"
#include <iostream>
#include <set>

ACLManager::ACLManager(const std::string& stateFilePath)
    : persistenceManager(stateFilePath) {}

bool ACLManager::saveToDisk() const {
    std::set<std::string> usernames;
    for (const auto& userPair : users) {
        usernames.insert(userPair.first);
    }

    std::map<std::string, std::map<std::string, std::set<Permission>>> filePerms;
    for (const auto& filePair : files) {
        filePerms[filePair.first] = filePair.second.getAllPermissions();
    }

    return persistenceManager.saveState(usernames, filePerms, auditLogger.getLogs());
}

bool ACLManager::loadFromDisk() {
    std::set<std::string> loadedUsers;
    std::map<std::string, std::map<std::string, std::set<Permission>>> loadedFiles;
    std::vector<std::string> loadedLogs;

    if (!persistenceManager.loadState(loadedUsers, loadedFiles, loadedLogs)) {
        return false;
    }

    users.clear();
    for (const auto& username : loadedUsers) {
        users.emplace(username, User(username));
    }

    files.clear();
    for (const auto& fileEntry : loadedFiles) {
        FileACL acl(fileEntry.first);
        for (const auto& userPermEntry : fileEntry.second) {
            for (Permission perm : userPermEntry.second) {
                acl.grantPermission(userPermEntry.first, perm);
            }
        }
        files.emplace(fileEntry.first, acl);
    }

    auditLogger.setLogs(loadedLogs);
    return true;
}

void ACLManager::addUser(const std::string& username) {
    if (username.empty()) {
        std::cout << "Username cannot be empty!\n";
        return;
    }

    if (users.find(username) != users.end()) {
        std::cout << "User '" << username << "' already exists!\n";
        return;
    }

    users.emplace(username, User(username));
    auditLogger.log("User added: " + username);
    std::cout << "User '" << username << "' added successfully.\n";
}

void ACLManager::removeUser(const std::string& username) {
    auto it = users.find(username);

    if (it == users.end()) {
        std::cout << "User '" << username << "' not found!\n";
        return;
    }

    for (auto& filePair : files) {
        filePair.second.removeUser(username);
    }

    users.erase(it);
    auditLogger.log("User removed: " + username);
    std::cout << "User '" << username << "' and their permissions removed.\n";
}

bool ACLManager::userExists(const std::string& username) const {
    return users.find(username) != users.end();
}

void ACLManager::showUsers() const {
    std::cout << "\n--- Registered Users ---\n";
    if (users.empty()) {
        std::cout << "No users registered.\n";
        return;
    }
    for (const auto& pair : users) {
        pair.second.displayInfo();
    }
}

void ACLManager::addFile(const std::string& filename) {
    if (files.find(filename) != files.end()) {
        std::cout << "File '" << filename << "' already exists!\n";
        return;
    }

    files.emplace(filename, FileACL(filename));
    auditLogger.log("File added: " + filename);
    std::cout << "File '" << filename << "' added successfully.\n";
}

void ACLManager::grantPermission(
    const std::string& username,
    const std::string& filename,
    Permission permission
) {
    if (!userExists(username)) {
        std::cout << "User '" << username << "' is not registered!\n";
        return;
    }

    auto it = files.find(filename);
    if (it == files.end()) {
        std::cout << "File not found!\n";
        return;
    }

    it->second.grantPermission(username, permission);

    auditLogger.log(
        username + " received " +
        permissionToString(permission) +
        " permission for " + filename
    );
    std::cout << "Permission granted.\n";
}

void ACLManager::revokePermission(
    const std::string& username,
    const std::string& filename,
    Permission permission
) {
    if (!userExists(username)) {
        std::cout << "User '" << username << "' is not registered!\n";
        return;
    }

    auto it = files.find(filename);
    if (it == files.end()) {
        std::cout << "File not found!\n";
        return;
    }

    it->second.revokePermission(username, permission);

    auditLogger.log(
        username + " lost " +
        permissionToString(permission) +
        " permission for " + filename
    );
    std::cout << "Permission revoked.\n";
}

bool ACLManager::hasPermission(
    const std::string& username,
    const std::string& filename,
    Permission permission
) const {
    return checkAccessWithReason(username, filename, permission).allowed;
}

AccessDecision ACLManager::checkAccessWithReason(
    const std::string& username,
    const std::string& filename,
    Permission permission
) const {
    bool isUserValid = userExists(username);
    auto fileIt = files.find(filename);
    bool isFileValid = (fileIt != files.end());

    std::set<Permission> assignedPerms;
    if (isUserValid && isFileValid) {
        assignedPerms = fileIt->second.getUserPermissions(username);
    }

    return permissionPolicy.evaluateAccess(
        isUserValid,
        isFileValid,
        assignedPerms,
        username,
        filename,
        permission
    );
}

void ACLManager::showACL(const std::string& filename) const {
    auto it = files.find(filename);
    if (it == files.end()) {
        std::cout << "File not found!\n";
        return;
    }
    it->second.showPermissions();
}

void ACLManager::showAuditLogs() const {
    auditLogger.showLogs();
}
