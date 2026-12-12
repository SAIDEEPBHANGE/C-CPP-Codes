#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int shortestPathBFS(vector<vector<int>> graph) {
        int n = static_cast<int>(graph.size()), all = (1 << n) - 1;
        vector<vector<int>> dist(n, vector<int>(1 << n, -1));
        queue<pair<int, int>> q;
        for (int node = 0; node < n; ++node) {
            int mask = 1 << node;
            dist[node][mask] = 0;
            q.push({node, mask});
        }
        while (!q.empty()) {
            auto [node, mask] = q.front(); q.pop();
            int steps = dist[node][mask];
            if (mask == all) return steps;
            for (int next : graph[node]) {
                int nextMask = mask | (1 << next);
                if (dist[next][nextMask] == -1) {
                    dist[next][nextMask] = steps + 1;
                    q.push({next, nextMask});
                }
            }
        }
        return 0;
    }
    int shortestPathSubsetDP(vector<vector<int>> graph) {
        int n = static_cast<int>(graph.size()), states = 1 << n;
        const int inf = INT_MAX / 4;
        vector<vector<int>> distance(n, vector<int>(n, inf));
        for (int i = 0; i < n; ++i) {
            distance[i][i] = 0;
            for (int next : graph[i]) distance[i][next] = 1;
        }
        for (int mid = 0; mid < n; ++mid)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    distance[i][j] = min(distance[i][j], distance[i][mid] + distance[mid][j]);
        vector<vector<int>> dp(states, vector<int>(n, inf));
        for (int i = 0; i < n; ++i) dp[1 << i][i] = 0;
        for (int mask = 1; mask < states; ++mask)
            for (int last = 0; last < n; ++last) if (dp[mask][last] < inf)
                for (int next = 0; next < n; ++next) if (!(mask & (1 << next))) {
                    int nextMask = mask | (1 << next);
                    dp[nextMask][next] = min(dp[nextMask][next], dp[mask][last] + distance[last][next]);
                }
        return *min_element(dp.back().begin(), dp.back().end());
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<vector<vector<int>>> tests = {
        {{1, 2, 3}, {0}, {0}, {0}},
        {{1}, {0, 2, 4}, {1, 3, 4}, {2}, {1, 2}},
        {{1}, {0, 2}, {1}}
    };
    Solution solution;
    for (auto test : tests)
        cout << "BFS: " << solution.shortestPathBFS(test)
             << ", Subset DP: " << solution.shortestPathSubsetDP(test) << '\n';
    return 0;
}