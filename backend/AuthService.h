#pragma once
#include "User.h"
#include <vector>
#include <string>
#include <mutex>

class AuthService {
private:
    std::string userFile;
    std::vector<User> users;
    std::mutex mtx;

    void loadUsers();
    void saveUsers();
    std::string hashPassword(const std::string& password);

public:
    AuthService(const std::string& filename = "users.json");
    bool registerUser(const std::string& username, const std::string& password);
    User* loginUser(const std::string& username, const std::string& password);
    User* getUserById(const std::string& id);
};
