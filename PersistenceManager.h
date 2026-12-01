#ifndef PERSISTENCEMANAGER_H
#define PERSISTENCEMANAGER_H

#include "Permission.h"
#include <map>
#include <set>
#include <string>
#include <vector>

class PersistenceManager {
private:
    std::string storageFilePath;

public:
    explicit PersistenceManager(const std::string& filePath = "acl_state.txt");

    bool saveState(
        const std::set<std::string>& usernames,
        const std::map<std::string, std::map<std::string, std::set<Permission>>>& filePermissions,
        const std::vector<std::string>& auditLogs
    ) const;

    bool loadState(
        std::set<std::string>& usernames,
        std::map<std::string, std::map<std::string, std::set<Permission>>>& filePermissions,
        std::vector<std::string>& auditLogs
    ) const;
};

#endif
