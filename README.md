# Access Control List (ACL) File Management System

**COME 361 – Operating Systems Term Project**  
**Course Instructor:** Yasemin Karagül

A modular C++17 console application simulating a user-based Access Control List (ACL) file permission model. The system supports user registration and removal with cascading permission cleanup, file registration, granular permission assignment (`Read`, `Write`, `Execute`), permission verification, audit trail logging, access decision policy evaluation, and state serialization/deserialization via `PersistenceManager`.

---

## 👥 Project Team & Responsibilities

* **Nehir T.:** User & File Management Module (`addUser`, `removeUser`, `userExists`, `showUsers`, `addFile`, `User` class)
* **Elif:** ACL Engine & Permission Matrix (`FileACL`, `grantPermission`, `revokePermission`, `removeUser`, `hasPermission`, `showPermissions`, `Permission`)
* **Nehir K.:** Audit Trail & CLI Application Core (`AuditLogger`, `showLogs`, `clearInputBuffer`, `selectPermission`, `userMenu`, `main`)

---

## 🏗️ Project Architecture & File Breakdown

| File(s) | Class / Function(s) | Responsibility |
| :--- | :--- | :--- |
| `Permission.h` / `Permission.cpp` | `Permission`, `permissionToString()` | Defines the `Permission` scoped enum (`Read`, `Write`, `Execute`) and converts enum values to lowercase display strings (`"read"`, `"write"`, `"execute"`, `"unknown"`). |
| `User.h` / `User.cpp` | `User` (`getName`, `displayInfo`) | Encapsulates a user's `name`, exposes `getName()`, and prints a formatted user card in `displayInfo()`. |
| `FileACL.h` / `FileACL.cpp` | `FileACL` (`grantPermission`, `revokePermission`, `removeUser`, `hasPermission`, `showPermissions`, `getFilename`) | Stores per-file permission sets keyed by username (`std::map<std::string, std::set<Permission>>`). Automatically removes empty user entries when all permissions are revoked. |
| `AuditLogger.h` / `AuditLogger.cpp` | `AuditLogger` (`log`, `showLogs`) | Appends security and management events to an in-memory `std::vector<std::string>` log history and prints all recorded entries. |
| `ACLManager.h` / `ACLManager.cpp` | `ACLManager` (`addUser`, `removeUser`, `userExists`, `showUsers`, `addFile`, `grantPermission`, `revokePermission`, `hasPermission`, `showACL`, `showAuditLogs`) | Central coordinator managing `std::map<std::string, FileACL> files`, `std::map<std::string, User> users`, and `AuditLogger auditLogger`. Cascades user deletion across every registered file's ACL. |
| `PermissionPolicy.h` / `PermissionPolicy.cpp` | `PermissionPolicy` (`evaluateAccess`), `AccessDecision` | Evaluates whether a user is registered, whether the target file exists, and whether the requested permission is present—returning `{bool allowed, std::string reason}`. |
| `PersistenceManager.h` / `PersistenceManager.cpp` | `PersistenceManager` (`saveState`, `loadState`), `permissionToToken`, `tokenToPermission` | Reads and writes `[USERS]`, `[FILES]` (`filename|username|READ/WRITE/EXECUTE`), and `[LOGS]` sections to a state file (defaults to `acl_state.txt`). |
| `main.cpp` | `main`, `userMenu`, `selectPermission`, `clearInputBuffer` | Drives the interactive CLI menus, validates integer inputs, flushes invalid input streams, and routes actions to `ACLManager`. |

---

## ✨ Key Features

* **User Lifecycle Management:**
  * Rejects empty usernames and duplicate registrations.
  * Removes a user from `users` and purges that user from every `FileACL` entry in `files`.
  * Lists all registered users or reports that no users are registered.
* **File & Permission Control:**
  * Registers files by filename and logs `"File added: <filename>"`.
  * Grants or revokes `Permission::Read`, `Permission::Write`, or `Permission::Execute` for registered users on existing files, recording each grant/revocation in `AuditLogger`.
* **Permission Queries & ACL Inspection:**
  * Checks whether a given user holds a specific permission on a file (`hasPermission`).
  * Prints all users and their assigned permissions for a file (`showACL`).
* **Audit Logging:**
  * Tracks user additions/removals, file additions, and permission grants/revocations.
* **Policy Evaluation & State Persistence Modules:**
  * Provides `PermissionPolicy::evaluateAccess(...)` for structured access checks with human-readable reasons.
  * Provides `PersistenceManager::saveState(...)` and `PersistenceManager::loadState(...)` for text-based state snapshots.

---

## 🛠️ Technical Specifications

* **Language Standard:** C++17
* **Standard Library Headers Used:** `<iostream>`, `<string>`, `<vector>`, `<map>`, `<set>`, `<fstream>`, `<sstream>`, `<limits>`
* **Supported Compilers:** MSVC (Visual Studio 2022) and GCC / MinGW (`g++`)
* **Default State File:** `acl_state.txt`

---

## 🚀 How to Compile and Run

Because the project spans multiple `.cpp` translation units, pass all source files when compiling.

### Using MSVC (Developer Command Prompt / x64 Native Tools)

```cmd
cl /std:c++17 /EHsc main.cpp ACLManager.cpp FileACL.cpp AuditLogger.cpp Permission.cpp PermissionPolicy.cpp PersistenceManager.cpp User.cpp /Fe:acl_manager.exe
acl_manager.exe
