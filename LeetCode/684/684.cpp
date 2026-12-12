#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool hasPath(int node, int target, const vector<vector<int>>& graph, vector<int>& seen) {
        if (node == target) return true;
        seen[node] = 1;
        for (int next : graph[node])
            if (!seen[next] && hasPath(next, target, graph, seen)) return true;
        return false;
    }
public:
    vector<int> findRedundantConnectionDSU(vector<vector<int>> edges) {
        int n = static_cast<int>(edges.size());
        vector<int> parent(n + 1), rank(n + 1);
        iota(parent.begin(), parent.end(), 0);
        function<int(int)> find = [&](int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); };
        for (const auto& edge : edges) {
            int a = find(edge[0]), b = find(edge[1]);
            if (a == b) return edge;
            if (rank[a] < rank[b]) swap(a, b);
            parent[b] = a;
            if (rank[a] == rank[b]) ++rank[a];
        }
        return {};
    }
    vector<int> findRedundantConnectionDFS(vector<vector<int>> edges) {
        int n = static_cast<int>(edges.size());
        vector<vector<int>> graph(n + 1);
        for (const auto& edge : edges) {
            vector<int> seen(n + 1);
            if (hasPath(edge[0], edge[1], graph, seen)) return edge;
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }
        return {};
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<vector<vector<int>>> tests = {
        {{1, 2}, {1, 3}, {2, 3}},
        {{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}},
        {{1, 2}, {2, 3}, {3, 1}}
    };
    Solution solution;
    for (auto edges : tests) {
        auto a = solution.findRedundantConnectionDSU(edges);
        auto b = solution.findRedundantConnectionDFS(edges);
        cout << "DSU: [" << a[0] << ", " << a[1] << "], DFS: ["
             << b[0] << ", " << b[1] << "]\n";
    }
    return 0;
}