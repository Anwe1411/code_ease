#pragma once
#include "Problem.h"
#include <vector>
#include <string>

class ProblemTracker {
private:
    std::string dataFile;
    std::vector<Problem> problems;

    void loadData();
    void saveData() const;

public:
    ProblemTracker(const std::string& filename = "data.json");

    // CRUD operations
    void addProblem(const Problem& p);
    bool updateProblem(const std::string& id, const Problem& updatedProblem);
    bool deleteProblem(const std::string& id);
    
    // Retrievals
    std::vector<Problem> getAllProblems(const std::string& userId = "") const;
    Problem* getProblemById(const std::string& id);
};
