#include "httplib.h"
#include "json.hpp"
#include "ProblemTracker.h"
#include "MistakeAnalyzer.h"
#include "AuthService.h"
#include "AIService.h"
#include "PracticeProblems.h"
#include <iostream>

using json = nlohmann::json;

void set_cors_headers(httplib::Response& res) {
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
    res.set_header("Access-Control-Allow-Headers", "Content-Type, User-ID");
}

int main() {
    httplib::Server svr;
    ProblemTracker tracker("data.json");
    AuthService authService("users.json");

    svr.Options(R"(.*)", [](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        res.status = 200;
    });

    // Auth Endpoints
    svr.Post("/register", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            auto j = json::parse(req.body);
            if (authService.registerUser(j["username"], j["password"])) {
                res.set_content(R"({"status":"success"})", "application/json");
            } else {
                res.status = 400;
                res.set_content(R"({"status":"error", "message":"User already exists"})", "application/json");
            }
        } catch (...) {
            res.status = 400;
            res.set_content(R"({"status":"error"})", "application/json");
        }
    });

    svr.Post("/login", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            auto j = json::parse(req.body);
            User* u = authService.loginUser(j["username"], j["password"]);
            if (u) {
                res.set_content(u->toJson().dump(), "application/json");
            } else {
                res.status = 401;
                res.set_content(R"({"status":"error", "message":"Invalid credentials"})", "application/json");
            }
        } catch (...) {
            res.status = 400;
            res.set_content(R"({"status":"error"})", "application/json");
        }
    });

    // Problems (User-aware)
    svr.Get("/problems", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        std::string userId = req.get_header_value("User-ID");
        auto problems = tracker.getAllProblems(userId);
        json j = json::array();
        for (const auto& p : problems) j.push_back(p.toJson());
        res.set_content(j.dump(), "application/json");
    });

    svr.Post("/problems", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            json j = json::parse(req.body);
            Problem p = Problem::fromJson(j);
            p.userId = req.get_header_value("User-ID");
            tracker.addProblem(p);
            res.status = 201;
            res.set_content(R"({"status":"success"})", "application/json");
        } catch (...) {
            res.status = 400;
            res.set_content(R"({"status":"error"})", "application/json");
        }
    });

    // DELETE /problems/:id
    svr.Delete(R"(/problems/([^/]+))", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        std::string id = req.matches[1];
        if (tracker.deleteProblem(id)) {
            res.set_content(R"({"status":"success"})", "application/json");
        } else {
            res.status = 404;
            res.set_content(R"({"status":"error"})", "application/json");
        }
    });

    // AI Endpoints
    svr.Post("/ai/analyze", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            auto j = json::parse(req.body);
            std::string analysis = AIService::analyzeMistake(j["code"], j["title"]);
            res.set_content(json{{"analysis", analysis}}.dump(), "application/json");
        } catch (...) {
            res.status = 400;
        }
    });

    svr.Post("/ai/run", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            auto j = json::parse(req.body);
            json result = AIService::validateCode(j["code"], j["title"]);
            res.set_content(result.dump(), "application/json");
        } catch (...) {
            res.status = 400;
        }
    });

    svr.Post("/ai/submit", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            auto j = json::parse(req.body);
            std::string userId = req.get_header_value("User-ID");
            json result = AIService::validateCode(j["code"], j["title"]);
            
            if (result["success"].get<bool>()) {
                Problem p;
                p.title = j["title"];
                p.difficulty = j.value("difficulty", "Medium");
                p.topics = j.value("topics", std::vector<std::string>{});
                p.status = "Solved";
                p.result = "correct";
                p.userId = userId;
                tracker.addProblem(p);
            }
            
            res.set_content(result.dump(), "application/json");
        } catch (...) {
            res.status = 400;
        }
    });

    svr.Post("/ai/solution", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        try {
            auto j = json::parse(req.body);
            std::string solution = AIService::getFullSolution(j["title"]);
            res.set_content(json{{"solution", solution}}.dump(), "application/json");
        } catch (...) {
            res.status = 400;
        }
    });



    // Insights
    svr.Get("/insights", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        std::string userId = req.get_header_value("User-ID");
        auto problems = tracker.getAllProblems(userId);
        Insights insights = MistakeAnalyzer::analyze(problems);
        json j;
        j["mostFrequentMistake"] = insights.mostFrequentMistake;
        j["weakestTopic"] = insights.weakestTopic;
        j["efficiencyScore"] = insights.efficiencyScore;
        j["humanReadableInsights"] = insights.humanReadableInsights;

        j["recommendations"] = insights.recommendations;
        res.set_content(j.dump(), "application/json");
    });

    // Practice
    svr.Get("/practice", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        auto problems = getPracticeProblems();
        json j = json::array();
        for (const auto& p : problems) {
            j.push_back({
                {"title", p.title},
                {"difficulty", p.difficulty},
                {"topic", p.topic},
                {"platform", p.platform}
            });
        }
        res.set_content(j.dump(), "application/json");
    });

    // Learning Path
    svr.Get("/learning-path", [&](const httplib::Request& req, httplib::Response& res) {
        set_cors_headers(res);
        std::string userId = req.get_header_value("User-ID");
        auto userProblems = tracker.getAllProblems(userId);
        Insights insights = MistakeAnalyzer::analyze(userProblems);

        // Count solved per topic
        std::map<std::string, int> solvedPerTopic;
        for (const auto& p : userProblems) {
            if (p.status == "Solved") {
                for (const auto& t : p.topics) solvedPerTopic[t]++;
            }
        }
        int totalSolved = 0;
        for (const auto& p : userProblems) if (p.status == "Solved") totalSolved++;

        // Helper to check if a topic is weak
        auto isWeak = [&](const std::string& topic) {
            for (const auto& wt : insights.weakTopics)
                if (topic.find(wt) != std::string::npos || wt.find(topic) != std::string::npos) return true;
            return false;
        };

        // Full topic plan
        struct Week { std::string topic, icon, easy1, easy2, med1, med2, hard; };
        std::vector<Week> weeks = {
            {"Strings",              "🔤", "Valid Palindrome",                    "",                                      "Longest Substring Without Repeating Characters", "Group Anagrams",       "Minimum Window Substring"},
            {"Stack & Queue",        "📚", "Valid Parentheses",                   "Implement Queue using Stacks",          "Min Stack",                                    "",                     "Sliding Window Maximum"},
            {"Dynamic Programming",  "🧠", "Climbing Stairs",                     "",                                      "Coin Change",                                  "Longest Increasing Subsequence", "Edit Distance"},
            {"Trees",                "🌲", "Binary Tree Inorder Traversal",       "",                                      "Validate Binary Search Tree",                  "Binary Tree Level Order Traversal", "Serialize and Deserialize Binary Tree"},
            {"Graphs",               "🕸", "",                                    "",                                      "Number of Islands",                            "Course Schedule",      "Word Ladder"}
        };

        // Sort: weak topics first
        std::stable_sort(weeks.begin(), weeks.end(), [&](const Week& a, const Week& b) {
            return isWeak(a.topic) > isWeak(b.topic);
        });

        json roadmap = json::array();
        int weekNum = 1;
        for (const auto& w : weeks) {
            json probs = json::array();
            if (!w.easy1.empty()) probs.push_back({{"title", w.easy1}, {"diff", "Easy"}});
            if (!w.easy2.empty()) probs.push_back({{"title", w.easy2}, {"diff", "Easy"}});
            if (!w.med1.empty())  probs.push_back({{"title", w.med1},  {"diff", "Medium"}});
            if (!w.med2.empty())  probs.push_back({{"title", w.med2},  {"diff", "Medium"}});
            if (!w.hard.empty())  probs.push_back({{"title", w.hard},  {"diff", "Hard"}});

            int topicSolved = solvedPerTopic.count(w.topic) ? solvedPerTopic.at(w.topic) : 0;
            int topicTotal  = (int)probs.size();
            std::string status = topicSolved == 0 ? "not_started" : (topicSolved >= topicTotal ? "completed" : "in_progress");

            roadmap.push_back({
                {"week",    "Week " + std::to_string(weekNum)},
                {"topic",   w.topic},
                {"icon",    w.icon},
                {"weak",    isWeak(w.topic)},
                {"status",  status},
                {"solved",  topicSolved},
                {"total",   topicTotal},
                {"problems", probs}
            });
            weekNum++;
        }

        // Final unlock challenge
        roadmap.push_back({
            {"week",     "Final"},
            {"topic",    "Mock Contest"},
            {"icon",     "🏆"},
            {"weak",     false},
            {"status",   totalSolved >= 10 ? "unlocked" : "locked"},
            {"solved",   0},
            {"total",    5},
            {"problems", json::array()}
        });

        json response = {
            {"roadmap", roadmap},
            {"summary", {
                {"totalSolved", totalSolved},
                {"weakTopics", insights.weakTopics},
                {"message", insights.weakTopics.empty()
                    ? "Follow this roadmap to master all CP topics step by step."
                    : "Personalized roadmap — your weak topics are prioritized first!"}
            }}
        };
        res.set_content(response.dump(), "application/json");
    });


    std::cout << "Server starting on http://localhost:8080..." << std::endl;
    svr.set_mount_point("/", "./frontend");
    svr.listen("0.0.0.0", 8080);
    return 0;
}
