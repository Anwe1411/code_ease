#include "MistakeAnalyzer.h"
#include <map>
#include <algorithm>

Insights MistakeAnalyzer::analyze(const std::vector<Problem>& problems) {
    Insights insights;

    std::map<std::string, int> mistakeCounts;
    std::map<std::string, int> topicFailureCounts;
    std::map<std::string, int> topicSolvedCounts;
    std::map<std::string, std::map<std::string, int>> topicMistakeCounts;

    int totalWrong = 0;
    int totalSolved = 0;
    int totalProblems = (int)problems.size();

    for (const auto& p : problems) {
        if (p.status == "Solved") {
            totalSolved++;
            for (const auto& topic : p.topics)
                topicSolvedCounts[topic]++;
        }

        if (p.result == "wrong") {
            totalWrong++;

            if (!p.mistakeType.empty())
                mistakeCounts[p.mistakeType]++;

            for (const auto& topic : p.topics) {
                topicFailureCounts[topic]++;
                if (!p.mistakeType.empty())
                    topicMistakeCounts[topic][p.mistakeType]++;
            }
        }
    }

    if (totalProblems > 0)
        insights.efficiencyScore = (double)totalSolved / totalProblems * 100.0;

    // Find most frequent mistake type
    int maxMistakeCount = 0;
    for (const auto& pair : mistakeCounts) {
        if (pair.second > maxMistakeCount) {
            maxMistakeCount = pair.second;
            insights.mostFrequentMistake = pair.first;
        }
    }

    // Build sorted list of weak topics
    std::vector<std::pair<std::string, int>> topicFailuresList(topicFailureCounts.begin(), topicFailureCounts.end());
    std::sort(topicFailuresList.begin(), topicFailuresList.end(),
        [](const std::pair<std::string,int>& a, const std::pair<std::string,int>& b){ return a.second > b.second; });

    for (const auto& tp : topicFailuresList) {
        const std::string& topic = tp.first;
        if (insights.weakestTopic.empty()) insights.weakestTopic = topic;
        insights.weakTopics.push_back(topic);

        // Per-topic dominant mistake
        std::string topMistake;
        int maxTopicMistake = 0;
        for (const auto& mp : topicMistakeCounts[topic]) {
            if (mp.second > maxTopicMistake) {
                maxTopicMistake = mp.second;
                topMistake = mp.first;
            }
        }
        if (!topMistake.empty())
            insights.topicMistakePatterns[topic] = topMistake;
    }

    // --- Generate human-readable insights for EVERY weak topic ---
    if (totalProblems == 0) {
        insights.humanReadableInsights.push_back("No problems recorded yet. Start solving to see your analysis!");
        insights.recommendations.push_back("Go to the Practice tab and attempt your first problem.");
        return insights;
    }

    // Overall performance
    std::string perfMsg = "You have solved " + std::to_string(totalSolved) + " out of " +
                          std::to_string(totalProblems) + " problems (" +
                          std::to_string((int)insights.efficiencyScore) + "% efficiency).";
    insights.humanReadableInsights.push_back(perfMsg);

    if (totalWrong == 0) {
        insights.humanReadableInsights.push_back("No mistakes recorded yet — keep up the great work!");
        insights.recommendations.push_back("Challenge yourself with Hard problems to push your limits.");
    } else {
        // Topic-specific insights map
        struct TopicAdvice {
            std::string weakInsight;
            std::string recommendation;
        };
        std::map<std::string, TopicAdvice> topicAdviceMap = {
            {"DP", {
                "You are struggling with Dynamic Programming.",
                "For DP: identify overlapping subproblems, define your state clearly, and write the recurrence relation before coding. Practice Climbing Stairs → Coin Change → Edit Distance in order."
            }},
            {"Dynamic Programming", {
                "You are struggling with Dynamic Programming.",
                "For DP: identify overlapping subproblems, define your state clearly, and write the recurrence relation before coding. Practice Climbing Stairs → Coin Change → Edit Distance in order."
            }},
            {"Graphs", {
                "You are struggling with Graph problems.",
                "For Graphs: master BFS (shortest path) and DFS (connectivity/cycles) first. Visualize the graph on paper before coding. Practice Number of Islands → Course Schedule → Word Ladder."
            }},
            {"Trees", {
                "You are struggling with Tree problems.",
                "For Trees: practice recursive thinking — most tree problems are solved with DFS. Know inorder, preorder, postorder traversals by heart. Practice Binary Tree Inorder → Validate BST → Level Order."
            }},
            {"Stack", {
                "You are struggling with Stack problems.",
                "For Stacks: think about what needs to be 'remembered' in LIFO order. Always ask: what information do I need to undo/reuse? Practice Valid Parentheses → Min Stack → Sliding Window Maximum."
            }},
            {"Stack & Queue", {
                "You are struggling with Stack & Queue problems.",
                "For Stack/Queue: Stacks handle LIFO order (brackets, undo), Queues handle FIFO order (BFS, sliding window). Practice Valid Parentheses → Implement Queue using Stacks → Sliding Window Maximum."
            }},
            {"Queue", {
                "You are struggling with Queue problems.",
                "For Queues: they are the core of BFS and sliding window problems. Use a deque (double-ended queue) when you need to pop from both ends efficiently."
            }},
            {"Strings", {
                "You are struggling with String problems.",
                "For Strings: use the sliding window pattern for substring problems, hashmaps for frequency counting. Practice Valid Palindrome → Longest Substring Without Repeating Characters → Group Anagrams."
            }},
            {"Arrays", {
                "You are struggling with Array problems.",
                "For Arrays: learn the two-pointer and sliding window techniques. Most O(N^2) brute force solutions can be reduced to O(N) using these patterns."
            }}
        };

        for (const auto& tp : topicFailuresList) {
            const std::string& topic = tp.first;
            int failed = tp.second;
            int solved = topicSolvedCounts.count(topic) ? topicSolvedCounts.at(topic) : 0;

            // Look up specific or generic advice
            if (topicAdviceMap.count(topic)) {
                insights.humanReadableInsights.push_back(
                    topicAdviceMap.at(topic).weakInsight +
                    " (" + std::to_string(failed) + " failed, " + std::to_string(solved) + " solved)"
                );
                insights.recommendations.push_back(topicAdviceMap.at(topic).recommendation);
            } else {
                insights.humanReadableInsights.push_back(
                    "You have " + std::to_string(failed) + " unsolved problem(s) in " + topic + "."
                );
                insights.recommendations.push_back(
                    "Study more " + topic + " problems and focus on spotting common patterns."
                );
            }

            // Add per-topic mistake detail if available
            if (insights.topicMistakePatterns.count(topic)) {
                insights.humanReadableInsights.push_back(
                    "In " + topic + ", your most common mistake is: '" + insights.topicMistakePatterns.at(topic) + "'."
                );
            }
        }

        // Global mistake insights
        if (insights.mostFrequentMistake == "logic error") {
            insights.humanReadableInsights.push_back("You often have logic errors. Dry run your code on paper before submitting.");
            insights.recommendations.push_back("Trace through your algorithm with a small example by hand before coding.");
        } else if (insights.mostFrequentMistake == "edge case failure") {
            insights.humanReadableInsights.push_back("You frequently miss edge cases (empty input, single element, large numbers).");
            insights.recommendations.push_back("Build a checklist: always test with n=0, n=1, all-same elements, and max constraints.");
        } else if (insights.mostFrequentMistake == "time complexity issue") {
            insights.humanReadableInsights.push_back("Your solutions often exceed time limits. Optimize your loops or data structures.");
            insights.recommendations.push_back("Before coding, calculate the Big-O of your approach and compare to constraints.");
        }

        // Encouragement
        if (totalSolved > 0) {
            insights.recommendations.push_back(
                "You've already solved " + std::to_string(totalSolved) + " problem(s) — keep the momentum going!"
            );
        }
    }

    return insights;
}
