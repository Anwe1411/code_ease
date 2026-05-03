#pragma once
#include <string>
#include <vector>
#include "json.hpp"

using json = nlohmann::json;

struct Problem {
    std::string id;
    std::string title;
    std::string platform; // e.g., LeetCode, Codeforces
    std::string difficulty; // Easy, Medium, Hard
    std::vector<std::string> topics; // e.g., DP, Graphs
    std::string status; // Solved, Attempted, ToDo
    int timeSpentMinutes = 0;
    std::string notes;
    std::string mistakePattern; // Weak area derived from mistakes
    std::string result; // "correct", "wrong"
    std::string mistakeType; // e.g., "logic error", "edge case failure", "time complexity issue"
    std::string userId; // Associated user ID

    // Serialization
    json toJson() const {
        return json{
            {"id", id},
            {"title", title},
            {"platform", platform},
            {"difficulty", difficulty},
            {"topics", topics},
            {"status", status},
            {"timeSpentMinutes", timeSpentMinutes},
            {"notes", notes},
            {"mistakePattern", mistakePattern},
            {"result", result},
            {"mistakeType", mistakeType},
            {"userId", userId}
        };
    }

    // Deserialization
    static Problem fromJson(const json& j) {
        Problem p;
        p.id = j.value("id", "");
        p.title = j.value("title", "");
        p.platform = j.value("platform", "");
        p.difficulty = j.value("difficulty", "");
        p.topics = j.value("topics", std::vector<std::string>{});
        p.status = j.value("status", "ToDo");
        p.timeSpentMinutes = j.value("timeSpentMinutes", 0);
        p.notes = j.value("notes", "");
        p.mistakePattern = j.value("mistakePattern", "");
        p.result = j.value("result", "");
        p.mistakeType = j.value("mistakeType", "");
        p.userId = j.value("userId", "");
        return p;
    }
};
