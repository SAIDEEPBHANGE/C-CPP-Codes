#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int networkDelayDijkstra(vector<vector<int>> times, int n, int k) {
        vector<vector<pair<int, int>>> graph(n + 1);
        for (auto edge : times) graph[edge[0]].push_back({edge[1], edge[2]});
        vector<int> dist(n + 1, INT_MAX);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        dist[k] = 0;
        pq.push({0, k});
        while (!pq.empty()) {
            auto [d, node] = pq.top(); pq.pop();
            if (d != dist[node]) continue;
            for (auto [next, weight] : graph[node])
                if (d + weight < dist[next]) {
                    dist[next] = d + weight;
                    pq.push({dist[next], next});
                }
        }
        int answer = *max_element(dist.begin() + 1, dist.end());
        return answer == INT_MAX ? -1 : answer;
    }
    int networkDelayBellmanFord(vector<vector<int>> times, int n, int k) {
        vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0;
        for (int i = 1; i < n; ++i) {
            bool changed = false;
            for (auto edge : times) {
                int u = edge[0], v = edge[1], w = edge[2];
                if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    changed = true;
                }
            }
            if (!changed) break;
        }
        int answer = *max_element(dist.begin() + 1, dist.end());
        return answer == INT_MAX ? -1 : answer;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    struct Test { vector<vector<int>> edges; int n, start; };
    vector<Test> tests = {
        {{{2, 1, 1}, {2, 3, 1}, {3, 4, 1}}, 4, 2},
        {{{1, 2, 1}}, 2, 1},
        {{{1, 2, 1}}, 3, 1}
    };
    Solution solution;
    for (auto test : tests)
        cout << "Dijkstra: " << solution.networkDelayDijkstra(test.edges, test.n, test.start)
             << ", Bellman-Ford: " << solution.networkDelayBellmanFord(test.edges, test.n, test.start) << '\n';
    return 0;
}