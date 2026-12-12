#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool validPathBFS(int n, vector<vector<int>>& edges, int source, int destination) {
        vector<vector<int>> graph(n);
        for (auto& edge : edges) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }
        vector<char> seen(n, false);
        queue<int> q; q.push(source); seen[source] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (u == destination) return true;
            for (int v : graph[u]) if (!seen[v]) { seen[v] = true; q.push(v); }
        }
        return false;
    }
    bool validPathDSU(int n, vector<vector<int>>& edges, int source, int destination) {
        vector<int> parent(n), rank(n, 0);
        iota(parent.begin(), parent.end(), 0);
        function<int(int)> find = [&](int u) {
            while (u != parent[u]) { parent[u] = parent[parent[u]]; u = parent[u]; }
            return u;
        };
        auto unite = [&](int u, int v) {
            u = find(u); v = find(v);
            if (u == v) return;
            if (rank[u] < rank[v]) swap(u, v);
            parent[v] = u;
            if (rank[u] == rank[v]) ++rank[u];
        };
        for (auto& edge : edges) unite(edge[0], edge[1]);
        return find(source) == find(destination);
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<tuple<int, vector<vector<int>>, int, int>> tests = {
        {3, {{0,1},{1,2},{2,0}}, 0, 2},
        {6, {{0,1},{0,2},{3,5},{5,4},{4,3}}, 0, 5},
        {3, {{0,1}}, 0, 2},
        {1, {}, 0, 0}
    };
    cout << "1971 Find if Path Exists in Graph\n";
    for (int i = 0; i < (int)tests.size(); ++i) {
        auto [n, edges, source, destination] = tests[i];
        Solution solution;
        bool a = solution.validPathBFS(n, edges, source, destination);
        bool b = solution.validPathDSU(n, edges, source, destination);
        cout << "Test " << i + 1 << ": bfs=" << (a ? "true" : "false")
             << " dsu=" << (b ? "true" : "false")
             << " comparison=" << (a == b ? "MATCH" : "DIFFER") << '\n';
    }
    return 0;
}