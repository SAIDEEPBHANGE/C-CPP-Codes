#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int swimDijkstra(vector<vector<int>> grid) {
        int n = static_cast<int>(grid.size());
        vector<vector<int>> best(n, vector<int>(n, INT_MAX));
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
        best[0][0] = grid[0][0];
        pq.push({best[0][0], 0, 0});
        const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        while (!pq.empty()) {
            auto [time, r, c] = pq.top(); pq.pop();
            if (time != best[r][c]) continue;
            if (r == n - 1 && c == n - 1) return time;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                    int next = max(time, grid[nr][nc]);
                    if (next < best[nr][nc]) {
                        best[nr][nc] = next;
                        pq.push({next, nr, nc});
                    }
                }
            }
        }
        return -1;
    }
    int swimBinarySearch(vector<vector<int>> grid) {
        int n = static_cast<int>(grid.size()), low = grid[0][0], high = n * n - 1;
        auto reachable = [&](int level) {
            if (grid[0][0] > level) return false;
            vector<vector<int>> seen(n, vector<int>(n));
            queue<pair<int, int>> q;
            q.push({0, 0});
            seen[0][0] = 1;
            const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
            while (!q.empty()) {
                auto [r, c] = q.front(); q.pop();
                if (r == n - 1 && c == n - 1) return true;
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < n && nc >= 0 && nc < n &&
                        !seen[nr][nc] && grid[nr][nc] <= level) {
                        seen[nr][nc] = 1;
                        q.push({nr, nc});
                    }
                }
            }
            return false;
        };
        while (low < high) {
            int mid = low + (high - low) / 2;
            if (reachable(mid)) high = mid;
            else low = mid + 1;
        }
        return low;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<vector<vector<int>>> tests = {
        {{0, 2}, {1, 3}},
        {{0, 1, 2, 3, 4}, {24, 23, 22, 21, 5}, {12, 13, 14, 15, 16},
         {11, 17, 18, 19, 20}, {10, 9, 8, 7, 6}},
        {{7}}
    };
    Solution solution;
    for (auto test : tests)
        cout << "Dijkstra: " << solution.swimDijkstra(test)
             << ", Binary search: " << solution.swimBinarySearch(test) << '\n';
    return 0;
}