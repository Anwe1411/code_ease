#include "MistakeAnalyzer.h"
#include <iostream>

int main() {
    std::vector<Problem> problems;
    
    Problem p1; p1.id="1"; p1.topics={"Arrays"}; p1.result="wrong"; p1.mistakeType="edge case failure";
    Problem p2; p2.id="2"; p2.topics={"DP"}; p2.result="wrong"; p2.mistakeType="logic error";
    Problem p3; p3.id="3"; p3.topics={"DP"}; p3.result="wrong"; p3.mistakeType="time complexity issue";
    Problem p4; p4.id="4"; p4.topics={"DP"}; p4.result="wrong"; p4.mistakeType="logic error";
    
    problems.push_back(p1);
    problems.push_back(p2);
    problems.push_back(p3);
    problems.push_back(p4);


    Insights insights = MistakeAnalyzer::analyze(problems);

    std::cout << "Weakest Topic: " << insights.weakestTopic << std::endl;
    std::cout << "Most Frequent Mistake: " << insights.mostFrequentMistake << std::endl;
    std::cout << "Insights:\n";
    for (const auto& msg : insights.humanReadableInsights) {
        std::cout << "- " << msg << std::endl;
    }

    return 0;
}
