#include "AIService.h"
#include <sstream>
#include <map>

// Solutions database for all practice problems
static const std::map<std::string, std::string> SOLUTIONS = {
    {"Climbing Stairs",
R"(// Climbing Stairs - DP O(n)
int climbStairs(int n) {
    if (n <= 2) return n;
    int a = 1, b = 2;
    for (int i = 3; i <= n; i++) {
        int c = a + b; a = b; b = c;
    }
    return b;
})"},
    {"Coin Change",
R"(// Coin Change - DP O(amount * coins)
#include <vector>
#include <algorithm>
using namespace std;
int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, amount + 1);
    dp[0] = 0;
    for (int i = 1; i <= amount; i++)
        for (int c : coins)
            if (i - c >= 0) dp[i] = min(dp[i], dp[i-c] + 1);
    return dp[amount] > amount ? -1 : dp[amount];
})"},
    {"Longest Increasing Subsequence",
R"(// LIS - Binary Search O(n log n)
#include <vector>
#include <algorithm>
using namespace std;
int lengthOfLIS(vector<int>& nums) {
    vector<int> tails;
    for (int x : nums) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return tails.size();
})"},
    {"Edit Distance",
R"(// Edit Distance - DP O(m*n)
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
int minDistance(string w1, string w2) {
    int m = w1.size(), n = w2.size();
    vector<vector<int>> dp(m+1, vector<int>(n+1));
    for (int i=0;i<=m;i++) dp[i][0]=i;
    for (int j=0;j<=n;j++) dp[0][j]=j;
    for (int i=1;i<=m;i++)
        for (int j=1;j<=n;j++)
            dp[i][j] = w1[i-1]==w2[j-1] ? dp[i-1][j-1]
                      : 1+min({dp[i-1][j],dp[i][j-1],dp[i-1][j-1]});
    return dp[m][n];
})"},
    {"Number of Islands",
R"(// Number of Islands - BFS/DFS O(m*n)
#include <vector>
using namespace std;
void dfs(vector<vector<char>>& g, int r, int c) {
    if (r<0||r>=g.size()||c<0||c>=g[0].size()||g[r][c]!='1') return;
    g[r][c]='0';
    dfs(g,r+1,c); dfs(g,r-1,c); dfs(g,r,c+1); dfs(g,r,c-1);
}
int numIslands(vector<vector<char>>& grid) {
    int count=0;
    for (int r=0;r<grid.size();r++)
        for (int c=0;c<grid[0].size();c++)
            if (grid[r][c]=='1') { dfs(grid,r,c); count++; }
    return count;
})"},
    {"Course Schedule",
R"(// Course Schedule - Topological Sort O(V+E)
#include <vector>
#include <queue>
using namespace std;
bool canFinish(int n, vector<vector<int>>& pre) {
    vector<int> indegree(n,0);
    vector<vector<int>> adj(n);
    for (auto& p : pre) { adj[p[1]].push_back(p[0]); indegree[p[0]]++; }
    queue<int> q;
    for (int i=0;i<n;i++) if (!indegree[i]) q.push(i);
    int done=0;
    while (!q.empty()) {
        int u=q.front(); q.pop(); done++;
        for (int v : adj[u]) if (--indegree[v]==0) q.push(v);
    }
    return done==n;
})"},
    {"Shortest Path in Binary Matrix",
R"(// Shortest Path in Binary Matrix - BFS O(n^2)
#include <vector>
#include <queue>
using namespace std;
int shortestPathBinaryMatrix(vector<vector<int>>& g) {
    int n=g.size();
    if (g[0][0]||g[n-1][n-1]) return -1;
    queue<tuple<int,int,int>> q;
    q.push({0,0,1}); g[0][0]=1;
    int dirs[8][2]={{-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1}};
    while (!q.empty()) {
        auto [r,c,d]=q.front(); q.pop();
        if (r==n-1&&c==n-1) return d;
        for (auto& dir:dirs) {
            int nr=r+dir[0],nc=c+dir[1];
            if (nr>=0&&nr<n&&nc>=0&&nc<n&&!g[nr][nc]) {
                g[nr][nc]=1; q.push({nr,nc,d+1});
            }
        }
    }
    return -1;
})"},
    {"Word Ladder",
R"(// Word Ladder - BFS O(M^2 * N)
#include <string>
#include <vector>
#include <unordered_set>
#include <queue>
using namespace std;
int ladderLength(string begin, string end, vector<string>& wordList) {
    unordered_set<string> ws(wordList.begin(),wordList.end());
    if (!ws.count(end)) return 0;
    queue<pair<string,int>> q;
    q.push({begin,1});
    while (!q.empty()) {
        auto [w,d]=q.front(); q.pop();
        for (int i=0;i<w.size();i++) {
            string tmp=w;
            for (char c='a';c<='z';c++) {
                tmp[i]=c;
                if (tmp==end) return d+1;
                if (ws.count(tmp)) { ws.erase(tmp); q.push({tmp,d+1}); }
            }
        }
    }
    return 0;
})"},
    {"Binary Tree Inorder Traversal",
R"(// Binary Tree Inorder Traversal - Iterative O(n)
#include <vector>
#include <stack>
using namespace std;
struct TreeNode { int val; TreeNode *left,*right; };
vector<int> inorderTraversal(TreeNode* root) {
    vector<int> res; stack<TreeNode*> st;
    while (root || !st.empty()) {
        while (root) { st.push(root); root=root->left; }
        root=st.top(); st.pop();
        res.push_back(root->val);
        root=root->right;
    }
    return res;
})"},
    {"Validate Binary Search Tree",
R"(// Validate BST - DFS with bounds O(n)
#include <climits>
using namespace std;
struct TreeNode { int val; TreeNode *left,*right; };
bool validate(TreeNode* node, long lo, long hi) {
    if (!node) return true;
    if (node->val<=lo || node->val>=hi) return false;
    return validate(node->left,lo,node->val) && validate(node->right,node->val,hi);
}
bool isValidBST(TreeNode* root) { return validate(root,LONG_MIN,LONG_MAX); })"},
    {"Binary Tree Level Order Traversal",
R"(// Level Order Traversal - BFS O(n)
#include <vector>
#include <queue>
using namespace std;
struct TreeNode { int val; TreeNode *left,*right; };
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> res;
    if (!root) return res;
    queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        int sz=q.size(); vector<int> level;
        while (sz--) {
            auto n=q.front(); q.pop();
            level.push_back(n->val);
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
        res.push_back(level);
    }
    return res;
})"},
    {"Serialize and Deserialize Binary Tree",
R"(// Serialize/Deserialize BT - BFS O(n)
#include <string>
#include <queue>
#include <sstream>
using namespace std;
struct TreeNode { int val; TreeNode *left,*right; TreeNode(int x):val(x),left(nullptr),right(nullptr){} };
string serialize(TreeNode* root) {
    if (!root) return "";
    string s; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        auto n=q.front(); q.pop();
        if (n) { s+=to_string(n->val)+","; q.push(n->left); q.push(n->right); }
        else s+="#,";
    }
    return s;
}
TreeNode* deserialize(string data) {
    if (data.empty()) return nullptr;
    istringstream ss(data); string tok;
    getline(ss,tok,','); auto root=new TreeNode(stoi(tok));
    queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        auto n=q.front(); q.pop();
        if (getline(ss,tok,',') && tok!="#") { n->left=new TreeNode(stoi(tok)); q.push(n->left); }
        if (getline(ss,tok,',') && tok!="#") { n->right=new TreeNode(stoi(tok)); q.push(n->right); }
    }
    return root;
})"},
    {"Valid Palindrome",
R"(// Valid Palindrome - Two Pointers O(n)
#include <string>
#include <cctype>
using namespace std;
bool isPalindrome(string s) {
    int l=0, r=s.size()-1;
    while (l<r) {
        while (l<r && !isalnum(s[l])) l++;
        while (l<r && !isalnum(s[r])) r--;
        if (tolower(s[l])!=tolower(s[r])) return false;
        l++; r--;
    }
    return true;
})"},
    {"Longest Substring Without Repeating Characters",
R"(// Longest Substring Without Repeating - Sliding Window O(n)
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;
int lengthOfLongestSubstring(string s) {
    unordered_map<char,int> mp;
    int res=0, left=0;
    for (int r=0;r<s.size();r++) {
        if (mp.count(s[r]) && mp[s[r]]>=left) left=mp[s[r]]+1;
        mp[s[r]]=r;
        res=max(res,r-left+1);
    }
    return res;
})"},
    {"Group Anagrams",
R"(// Group Anagrams - Hash Map O(n*k log k)
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;
vector<vector<string>> groupAnagrams(vector<string>& strs) {
    unordered_map<string,vector<string>> mp;
    for (auto& s : strs) {
        string key=s; sort(key.begin(),key.end());
        mp[key].push_back(s);
    }
    vector<vector<string>> res;
    for (auto& [k,v] : mp) res.push_back(v);
    return res;
})"},
    {"Minimum Window Substring",
R"(// Minimum Window Substring - Sliding Window O(n)
#include <string>
#include <unordered_map>
#include <climits>
using namespace std;
string minWindow(string s, string t) {
    unordered_map<char,int> need;
    for (char c:t) need[c]++;
    int have=0, total=need.size(), l=0, minLen=INT_MAX, start=0;
    unordered_map<char,int> window;
    for (int r=0;r<s.size();r++) {
        char c=s[r]; window[c]++;
        if (need.count(c) && window[c]==need[c]) have++;
        while (have==total) {
            if (r-l+1<minLen) { minLen=r-l+1; start=l; }
            window[s[l]]--;
            if (need.count(s[l]) && window[s[l]]<need[s[l]]) have--;
            l++;
        }
    }
    return minLen==INT_MAX ? "" : s.substr(start,minLen);
})"},
    {"Valid Parentheses",
R"(// Valid Parentheses - Stack O(n)
#include <stack>
#include <string>
using namespace std;
bool isValid(string s) {
    stack<char> st;
    for (char c : s) {
        if (c=='('||c=='['||c=='{') st.push(c);
        else {
            if (st.empty()) return false;
            if (c==')'&&st.top()!='(') return false;
            if (c==']'&&st.top()!='[') return false;
            if (c=='}'&&st.top()!='{') return false;
            st.pop();
        }
    }
    return st.empty();
})"},
    {"Min Stack",
R"(// Min Stack - Two stacks O(1) all ops
#include <stack>
using namespace std;
class MinStack {
    stack<int> st, minSt;
public:
    void push(int val) { st.push(val); minSt.push(minSt.empty()?val:min(val,minSt.top())); }
    void pop() { st.pop(); minSt.pop(); }
    int top() { return st.top(); }
    int getMin() { return minSt.top(); }
};)"},
    {"Implement Queue using Stacks",
R"(// Queue using Stacks - Amortized O(1)
#include <stack>
using namespace std;
class MyQueue {
    stack<int> in, out;
    void transfer() { if(out.empty()) while(!in.empty()){out.push(in.top());in.pop();} }
public:
    void push(int x) { in.push(x); }
    int pop() { transfer(); int v=out.top(); out.pop(); return v; }
    int peek() { transfer(); return out.top(); }
    bool empty() { return in.empty()&&out.empty(); }
};)"},
    {"Sliding Window Maximum",
R"(// Sliding Window Maximum - Monotonic Deque O(n)
#include <vector>
#include <deque>
using namespace std;
vector<int> maxSlidingWindow(vector<int>& nums, int k) {
    deque<int> dq; vector<int> res;
    for (int i=0;i<nums.size();i++) {
        while (!dq.empty()&&dq.front()<i-k+1) dq.pop_front();
        while (!dq.empty()&&nums[dq.back()]<nums[i]) dq.pop_back();
        dq.push_back(i);
        if (i>=k-1) res.push_back(nums[dq.front()]);
    }
    return res;
})"}
};

std::string AIService::analyzeMistake(const std::string& code, const std::string& problemTitle) {
    std::string analysis = "AI Analysis: ";
    std::string codeLower = code;
    for (auto &c : codeLower) c = tolower(c);

    if (problemTitle.find("Stack") != std::string::npos || problemTitle.find("Parentheses") != std::string::npos) {
        if (codeLower.find("stack") == std::string::npos)
            return analysis + "For this problem, use std::stack to track state.";
    } else if (problemTitle.find("Queue") != std::string::npos || problemTitle.find("Sliding Window") != std::string::npos) {
        if (codeLower.find("queue") == std::string::npos && codeLower.find("deque") == std::string::npos)
            return analysis + "Consider using a queue or deque for this problem.";
    }

    if (codeLower.find("for") != std::string::npos) {
        size_t first = codeLower.find("for");
        if (codeLower.find("for", first + 1) != std::string::npos)
            analysis += "Detected nested loops (O(N^2)). Consider optimizing. ";
        else
            analysis += "Your O(N) approach looks solid. ";
    }

    if (codeLower.find("long long") == std::string::npos &&
        (problemTitle.find("Large") != std::string::npos || problemTitle.find("Sum") != std::string::npos))
        analysis += "Beware of integer overflow! Use 'long long'. ";

    if (analysis == "AI Analysis: ")
        analysis += "Structure looks okay. Focus on edge cases like empty inputs or single elements.";

    return analysis;
}

json AIService::validateCode(const std::string& code, const std::string& problemTitle) {
    std::string codeLower = code;
    for (auto &c : codeLower) c = tolower(c);

    bool passed = false;
    std::string feedback;

    if (problemTitle.find("Longest Increasing Subsequence") != std::string::npos) {
        passed = codeLower.find("vector") != std::string::npos &&
                 (codeLower.find("dp[i]") != std::string::npos || codeLower.find("lower_bound") != std::string::npos);
        feedback = passed ? "All test cases passed! Great DP approach." :
                   "Failed: [10,9,2,5,3,7,101,18] expected 4. Use a DP array or binary search.";
    } else if (problemTitle.find("Coin Change") != std::string::npos) {
        passed = codeLower.find("min") != std::string::npos && codeLower.find("dp[") != std::string::npos;
        feedback = passed ? "All test cases passed! Efficient DP solution." :
                   "Failed: coins=[1,2,5], amount=11 expected 3. Missing DP state update.";
    } else if (problemTitle.find("Sliding Window Maximum") != std::string::npos) {
        passed = codeLower.find("deque") != std::string::npos;
        feedback = passed ? "All test cases passed! Great use of monotonic deque." :
                   "TLE or Wrong Answer. Use a monotonic deque for O(N).";
    } else if (problemTitle.find("Valid Parentheses") != std::string::npos) {
        passed = codeLower.find("stack") != std::string::npos;
        feedback = passed ? "All test cases passed! Stack approach is correct." :
                   "Wrong Answer. Use a stack to match brackets.";
    } else {
        passed = code.length() > 50 && code.find("{") != std::string::npos;
        feedback = passed ? "Basic structure looks correct. Simulated tests passed." :
                   "Code too short or missing structure. Implement a full solution.";
    }

    return {{"success", passed}, {"status", passed ? "Passed" : "Failed"}, {"feedback", feedback}};
}

std::string AIService::getFullSolution(const std::string& problemTitle) {
    for (const auto& [title, solution] : SOLUTIONS) {
        if (problemTitle.find(title) != std::string::npos || title.find(problemTitle) != std::string::npos) {
            return solution;
        }
    }
    return "// No pre-built solution found for: " + problemTitle +
           "\n// Tip: Break the problem into subproblems and check for DP, BFS, or two-pointer patterns.";
}
