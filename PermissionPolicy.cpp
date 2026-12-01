#include "PermissionPolicy.h"

AccessDecision PermissionPolicy::evaluateAccess(
    bool userRegistered,
    bool fileExists,
    const std::set<Permission>& assignedPermissions,
    const std::string& username,
    const std::string& filename,
    Permission requestedPermission
) const {
    if (!userRegistered) {
        return {false, "User '" + username + "' is not registered."};
    }

    if (!fileExists) {
        return {false, "File '" + filename + "' does not exist."};
    }

    bool hasPerm = assignedPermissions.count(requestedPermission) > 0;
    if (!hasPerm) {
        return {
            false,
            "User '" + username + "' lacks '" +
            permissionToString(requestedPermission) + "' permission on '" + filename + "'."
        };
    }

    return {
        true,
        "User '" + username + "' has '" +
        permissionToString(requestedPermission) + "' permission on '" + filename + "'."
    };
}
