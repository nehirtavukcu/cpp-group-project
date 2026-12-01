#ifndef PERMISSIONPOLICY_H
#define PERMISSIONPOLICY_H

#include "Permission.h"
#include <set>
#include <string>

struct AccessDecision {
    bool allowed;
    std::string reason;
};

class PermissionPolicy {
public:
    AccessDecision evaluateAccess(
        bool userRegistered,
        bool fileExists,
        const std::set<Permission>& assignedPermissions,
        const std::string& username,
        const std::string& filename,
        Permission requestedPermission
    ) const;
};

#endif
