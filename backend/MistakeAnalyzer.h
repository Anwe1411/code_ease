#pragma once
#include <vector>
#include <string>
#include "Problem.h"

struct Insights {
    std::string mostFrequentMistake;
    std::string weakestTopic;
    double efficiencyScore = 0.0;
    std::vector<std::string> weakTopics;
    std::vector<std::string> humanReadableInsights;
    std::vector<std::string> recommendations;
    std::map<std::string, std::string> topicMistakePatterns; // Topic -> Most frequent mistake in that topic
};


class MistakeAnalyzer {
public:
    static Insights analyze(const std::vector<Problem>& problems);
};
