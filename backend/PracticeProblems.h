#pragma once
#include <vector>
#include "Problem.h"

struct PracticeProblem {
    std::string title;
    std::string difficulty;
    std::string topic;
    std::string platform;

    PracticeProblem(std::string t, std::string d, std::string tp, std::string p = "Practice")
        : title(t), difficulty(d), topic(tp), platform(p) {}
};

inline std::vector<PracticeProblem> getPracticeProblems() {
    return {
        // DP
        {"Climbing Stairs", "Easy", "DP"},
        {"Coin Change", "Medium", "DP"},
        {"Longest Increasing Subsequence", "Medium", "DP"},
        {"Edit Distance", "Hard", "DP"},
        
        // Graphs
        {"Number of Islands", "Medium", "Graphs"},
        {"Course Schedule", "Medium", "Graphs"},
        {"Shortest Path in Binary Matrix", "Medium", "Graphs"},
        {"Word Ladder", "Hard", "Graphs"},
        
        // Trees
        {"Binary Tree Inorder Traversal", "Easy", "Trees"},
        {"Validate Binary Search Tree", "Medium", "Trees"},
        {"Binary Tree Level Order Traversal", "Medium", "Trees"},
        {"Serialize and Deserialize Binary Tree", "Hard", "Trees"},
        
        // Strings
        {"Valid Palindrome", "Easy", "Strings"},
        {"Longest Substring Without Repeating Characters", "Medium", "Strings"},
        {"Group Anagrams", "Medium", "Strings"},
        {"Minimum Window Substring", "Hard", "Strings"},

        // Stack & Queue
        {"Valid Parentheses", "Easy", "Stack"},
        {"Min Stack", "Medium", "Stack"},
        {"Implement Queue using Stacks", "Easy", "Queue"},
        {"Sliding Window Maximum", "Hard", "Queue"}
    };
}
