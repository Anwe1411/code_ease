#include "AuthService.h"
#include <fstream>
#include <iostream>
#include <ctime>

AuthService::AuthService(const std::string& filename) : userFile(filename) {
    loadUsers();
}

void AuthService::loadUsers() {
    std::ifstream file(userFile);
    if (!file.is_open()) return;
    try {
        json j;
        file >> j;
        for (const auto& item : j) {
            users.push_back(User::fromJson(item));
        }
    } catch (...) {}
}

void AuthService::saveUsers() {
    std::ofstream file(userFile);
    json j = json::array();
    for (const auto& u : users) {
        j.push_back(u.toJson());
    }
    file << j.dump(4);
}

std::string AuthService::hashPassword(const std::string& password) {
    // Simple mock hash for demonstration (In production, use BCrypt/Scrypt)
    size_t hash = std::hash<std::string>{}(password + "cp_salt");
    return std::to_string(hash);
}

bool AuthService::registerUser(const std::string& username, const std::string& password) {
    std::lock_guard<std::mutex> lock(mtx);
    for (const auto& u : users) {
        if (u.username == username) return false;
    }
    User newUser;
    newUser.id = "user_" + std::to_string(std::time(nullptr));
    newUser.username = username;
    newUser.passwordHash = hashPassword(password);
    users.push_back(newUser);
    saveUsers();
    return true;
}

User* AuthService::loginUser(const std::string& username, const std::string& password) {
    std::lock_guard<std::mutex> lock(mtx);
    std::string hash = hashPassword(password);
    for (auto& u : users) {
        if (u.username == username && u.passwordHash == hash) {
            return &u;
        }
    }
    return nullptr;
}

User* AuthService::getUserById(const std::string& id) {
    for (auto& u : users) {
        if (u.id == id) return &u;
    }
    return nullptr;
}
