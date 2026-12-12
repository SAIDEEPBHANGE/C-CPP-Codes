#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> sumOfDistancesReroot(int n, vector<vector<int>> edges) {
        vector<vector<int>> graph(n);
        for (auto edge : edges) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }
        vector<int> subtree(n, 1), answer(n);
        function<void(int, int)> build = [&](int node, int parent) {
            for (int child : graph[node]) if (child != parent) {
                build(child, node);
                subtree[node] += subtree[child];
                answer[node] += answer[child] + subtree[child];
            }
        };
        build(0, -1);
        function<void(int, int)> reroot = [&](int node, int parent) {
            for (int child : graph[node]) if (child != parent) {
                answer[child] = answer[node] - subtree[child] + (n - subtree[child]);
                reroot(child, node);
            }
        };
        reroot(0, -1);
        return answer;
    }
    vector<int> sumOfDistancesBFS(int n, vector<vector<int>> edges) {
        vector<vector<int>> graph(n);
        for (auto edge : edges) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }
        vector<int> answer(n);
        for (int start = 0; start < n; ++start) {
            vector<int> dist(n, -1);
            queue<int> q;
            q.push(start);
            dist[start] = 0;
            while (!q.empty()) {
                int node = q.front(); q.pop();
                for (int next : graph[node]) if (dist[next] == -1) {
                    dist[next] = dist[node] + 1;
                    q.push(next);
                }
            }
            answer[start] = accumulate(dist.begin(), dist.end(), 0);
        }
        return answer;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    struct Test { int n; vector<vector<int>> edges; };
    vector<Test> tests = {
        {6, {{0, 1}, {0, 2}, {2, 3}, {2, 4}, {2, 5}}},
        {1, {}},
        {4, {{0, 1}, {1, 2}, {2, 3}}}
    };
    Solution solution;
    for (auto test : tests) {
        auto a = solution.sumOfDistancesReroot(test.n, test.edges);
        auto b = solution.sumOfDistancesBFS(test.n, test.edges);
        cout << "Rerooting: ";
        for (int x : a) cout << x << ' ';
        cout << "| BFS: ";
        for (int x : b) cout << x << ' ';
        cout << '\n';
    }
    return 0;
}