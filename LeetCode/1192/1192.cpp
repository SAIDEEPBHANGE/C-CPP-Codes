#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>> graph;
    vector<int> discovery, low;
    int timer;
    void tarjan(int node, int parent, vector<vector<int>>& answer) {
        discovery[node] = low[node] = ++timer;
        for (int next : graph[node]) {
            if (next == parent) continue;
            if (discovery[next]) low[node] = min(low[node], discovery[next]);
            else {
                tarjan(next, node, answer);
                low[node] = min(low[node], low[next]);
                if (low[next] > discovery[node]) answer.push_back({min(node, next), max(node, next)});
            }
        }
    }
    bool reachesAll(int n, int blockedA, int blockedB) {
        vector<char> seen(n, false);
        stack<int> st; st.push(0); seen[0] = true;
        int count = 0;
        while (!st.empty()) {
            int u = st.top(); st.pop(); ++count;
            for (int v : graph[u]) {
                if ((u == blockedA && v == blockedB) || (u == blockedB && v == blockedA)) continue;
                if (!seen[v]) { seen[v] = true; st.push(v); }
            }
        }
        return count == n;
    }
public:
    vector<vector<int>> criticalConnectionsTarjan(int n, vector<vector<int>>& connections) {
        graph.assign(n, {}); discovery.assign(n, 0); low.assign(n, 0); timer = 0;
        for (auto& edge : connections) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }
        vector<vector<int>> answer;
        tarjan(0, -1, answer);
        sort(answer.begin(), answer.end());
        return answer;
    }
    vector<vector<int>> criticalConnectionsBrute(int n, vector<vector<int>>& connections) {
        graph.assign(n, {});
        for (auto& edge : connections) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }
        vector<vector<int>> answer;
        for (auto& edge : connections) {
            if (!reachesAll(n, edge[0], edge[1])) answer.push_back({min(edge[0], edge[1]), max(edge[0], edge[1])});
        }
        sort(answer.begin(), answer.end());
        answer.erase(unique(answer.begin(), answer.end()), answer.end());
        return answer;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<pair<int, vector<vector<int>>>> tests = {
        {4, {{0,1},{1,2},{2,0},{1,3}}},
        {2, {{0,1}}},
        {6, {{0,1},{1,2},{2,0},{1,3},{3,4},{4,5},{5,3}}},
        {5, {{0,1},{1,2},{2,3},{3,4},{0,4}}}
    };
    cout << "1192 Critical Connections in a Network\n";
    for (int i = 0; i < (int)tests.size(); ++i) {
        Solution solution;
        auto a = solution.criticalConnectionsTarjan(tests[i].first, tests[i].second);
        auto b = solution.criticalConnectionsBrute(tests[i].first, tests[i].second);
        cout << "Test " << i + 1 << ": tarjan=";
        for (auto& edge : a) cout << '[' << edge[0] << ',' << edge[1] << ']';
        cout << " brute=" << (a == b ? "MATCH" : "DIFFER") << '\n';
    }
    return 0;
}