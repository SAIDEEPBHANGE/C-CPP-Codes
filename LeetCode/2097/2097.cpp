#include <bits/stdc++.h>
using namespace std;
class Solution {
private:
    // Approach 1: Hierholzer's Algorithm (DFS)
    unordered_map<int, vector<int>> adj;
    vector<int> result;
    void dfs(int node) {
        while (!adj[node].empty()) {
            int next = adj[node].back();
            adj[node].pop_back();
            dfs(next);
        }
        result.push_back(node);
    }
public:
    // Approach 1: DFS - Hierholzer's Algorithm
    vector<vector<int>> validArrangementDFS(vector<vector<int>>& pairs) {
        adj.clear();
        result.clear();
        unordered_map<int, int> indegree, outdegree;
        // Build adjacency list and calculate degrees
        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            outdegree[p[0]]++;
            indegree[p[1]]++;
        }
        // Find starting node
        int startPoint = pairs[0][0];
        for (auto& [node, out] : outdegree) {
            if (out - indegree[node] == 1) {
                startPoint = node;
                break;
            }
        }
        // Perform DFS
        dfs(startPoint);
        // Reverse Eulerian path
        reverse(result.begin(), result.end());
        // Convert nodes into directed pairs
        vector<vector<int>> answer;
        for (int i = 1; i < (int)result.size(); i++) {
            answer.push_back({result[i - 1], result[i]});
        }
        return answer;
    }
    // Approach 2: Iterative Hierholzer's Algorithm
    vector<vector<int>> validArrangementIterative(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> indegree, outdegree;
        // Build graph
        for (auto& p : pairs) {
            graph[p[0]].push_back(p[1]);
            outdegree[p[0]]++;
            indegree[p[1]]++;
        }
        // Find starting node
        int start = pairs[0][0];
        for (auto& [node, out] : outdegree) {
            if (out - indegree[node] == 1) {
                start = node;
                break;
            }
        }
        // Iterative DFS using stack
        vector<int> path;
        stack<int> st;
        st.push(start);
        while (!st.empty()) {
            int node = st.top();
            if (!graph[node].empty()) {
                int next = graph[node].back();
                graph[node].pop_back();
                st.push(next);
            } else {
                path.push_back(node);
                st.pop();
            }
        }
        reverse(path.begin(), path.end());
        // Convert nodes into pairs
        vector<vector<int>> answer;
        for (int i = 1; i < (int)path.size(); i++) {
            answer.push_back({path[i - 1], path[i]});
        }
        return answer;
    }
    // Approach 3: DFS with edge indices
    vector<vector<int>> validArrangementIndexDFS(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> indegree, outdegree;
        for (int i = 0; i < (int)pairs.size(); i++) {
            int u = pairs[i][0];
            int v = pairs[i][1];
            graph[u].push_back(i);
            outdegree[u]++;
            indegree[v]++;
        }
        int start = pairs[0][0];
        for (auto& [node, out] : outdegree) {
            if (out - indegree[node] == 1) {
                start = node;
                break;
            }
        }
        vector<int> path;
        vector<int> answerIndices;
        function<void(int)> solve = [&](int node) {
            while (!graph[node].empty()) {
                int idx = graph[node].back();
                graph[node].pop_back();
                solve(pairs[idx][1]);
                answerIndices.push_back(idx);
            }
        };
        solve(start);
        reverse(answerIndices.begin(), answerIndices.end());
        vector<vector<int>> answer;
        for (int idx : answerIndices) {
            answer.push_back(pairs[idx]);
        }
        return answer;
    }
};
// Helper function to print results
void printResult(const string& approach,
                 const vector<vector<int>>& result) {
    cout << approach << ": ";
    for (const auto& p : result) {
        cout << "[" << p[0] << "," << p[1] << "] ";
    }
    cout << "\n";
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    Solution sol;
    // Hardcoded test cases
    vector<vector<vector<int>>> testCases = {
        {{5, 1}, {4, 5}, {11, 9}, {9, 4}},
        {{1, 3}, {3, 2}, {2, 1}},
        {{1, 2}, {2, 3}, {3, 4}},
        {{1, 2}, {1, 3}, {2, 1}, {3, 1}}
    };
    for (int i = 0; i < (int)testCases.size(); i++) {
        cout << "\nTest Case " << i + 1 << ":\n";
        auto pairs1 = testCases[i];
        auto pairs2 = testCases[i];
        auto pairs3 = testCases[i];
        auto ans1 = sol.validArrangementDFS(pairs1);
        auto ans2 = sol.validArrangementIterative(pairs2);
        auto ans3 = sol.validArrangementIndexDFS(pairs3);
        printResult("DFS Hierholzer       ", ans1);
        printResult("Iterative Hierholzer ", ans2);
        printResult("Index-based DFS      ", ans3);
    }
    return 0;
}
