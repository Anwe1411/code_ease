#include "ProblemTracker.h"
#include <fstream>
#include <iostream>

ProblemTracker::ProblemTracker(const std::string& filename) : dataFile(filename) {
    loadData();
}

void ProblemTracker::loadData() {
    std::ifstream file(dataFile);
    if (!file.is_open()) {
        // File might not exist yet, that's fine
        return;
    }

    try {
        json j;
        file >> j;
        for (const auto& item : j) {
            problems.push_back(Problem::fromJson(item));
        }
    } catch (const json::exception& e) {
        std::cerr << "Error parsing JSON data: " << e.what() << std::endl;
    }
}

void ProblemTracker::saveData() const {
    std::ofstream file(dataFile);
    if (!file.is_open()) {
        std::cerr << "Error opening file for writing: " << dataFile << std::endl;
        return;
    }

    json j = json::array();
    for (const auto& p : problems) {
        j.push_back(p.toJson());
    }
    file << j.dump(4); // pretty print with 4 spaces
}

void ProblemTracker::addProblem(const Problem& p) {
    // Check if problem with same title and userId already exists
    for (auto& existing : problems) {
        if (existing.title == p.title && existing.userId == p.userId) {
            // Update existing problem
            std::string originalId = existing.id;
            std::string originalUserId = existing.userId;
            existing = p;
            existing.id = originalId; // Preserve original ID
            existing.userId = originalUserId; // Preserve original userId
            saveData();
            return;
        }
    }

    // Generate simple ID if empty
    Problem newProblem = p;
    if (newProblem.id.empty()) {
        newProblem.id = "prob_" + std::to_string(std::time(nullptr)) + "_" + std::to_string(rand() % 1000);
    }
    problems.push_back(newProblem);
    saveData();
}


bool ProblemTracker::updateProblem(const std::string& id, const Problem& updatedProblem) {
    for (auto& p : problems) {
        if (p.id == id) {
            p = updatedProblem;
            p.id = id; // Ensure ID doesn't change
            saveData();
            return true;
        }
    }
    return false;
}

bool ProblemTracker::deleteProblem(const std::string& id) {
    for (auto it = problems.begin(); it != problems.end(); ++it) {
        if (it->id == id) {
            problems.erase(it);
            saveData();
            return true;
        }
    }
    return false;
}

std::vector<Problem> ProblemTracker::getAllProblems(const std::string& userId) const {
    if (userId.empty()) return problems;
    std::vector<Problem> userProblems;
    for (const auto& p : problems) {
        if (p.userId == userId) {
            userProblems.push_back(p);
        }
    }
    return userProblems;
}

Problem* ProblemTracker::getProblemById(const std::string& id) {
    for (auto& p : problems) {
        if (p.id == id) {
            return &p;
        }
    }
    return nullptr;
}
