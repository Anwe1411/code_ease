#pragma once
#include <string>
#include "json.hpp"

using json = nlohmann::json;

struct User {
    std::string id;
    std::string username;
    std::string passwordHash;

    json toJson() const {
        return {
            {"id", id},
            {"username", username},
            {"passwordHash", passwordHash}
        };
    }

    static User fromJson(const json& j) {
        User u;
        u.id = j.value("id", "");
        u.username = j.value("username", "");
        u.passwordHash = j.value("passwordHash", "");
        return u;
    }
};
