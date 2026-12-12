#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int orangesRottingBFS(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid.empty() ? 0 : grid[0].size();
        queue<pair<int, int>> q;
        int fresh = 0;
        for (int r = 0; r < rows; ++r) for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == 2) q.push({r, c});
            if (grid[r][c] == 1) ++fresh;
        }
        int minutes = 0, dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
        while (!q.empty()) {
            int level = q.size();
            while (level--) {
                auto [r, c] = q.front(); q.pop();
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                        grid[nr][nc] = 2; --fresh; q.push({nr, nc});
                    }
                }
            }
            if (!q.empty()) ++minutes;
        }
        return fresh == 0 ? minutes : -1;
    }
    int orangesRottingHeap(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid.empty() ? 0 : grid[0].size();
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
        int fresh = 0;
        for (int r = 0; r < rows; ++r) for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == 2) pq.push({0, r, c});
            if (grid[r][c] == 1) ++fresh;
        }
        int answer = 0, dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
        while (!pq.empty()) {
            auto [time, r, c] = pq.top(); pq.pop();
            answer = max(answer, time);
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2; --fresh; pq.push({time + 1, nr, nc});
                }
            }
        }
        return fresh == 0 ? answer : -1;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<vector<vector<int>>> tests = {
        {{2,1,1},{1,1,0},{0,1,1}},
        {{2,1,1},{0,1,1},{1,0,1}},
        {{0,2}},
        {{1},{1},{1}}
    };
    cout << "994 Rotting Oranges\n";
    for (int i = 0; i < (int)tests.size(); ++i) {
        Solution solution;
        auto aGrid = tests[i], bGrid = tests[i];
        int a = solution.orangesRottingBFS(aGrid);
        int b = solution.orangesRottingHeap(bGrid);
        cout << "Test " << i + 1 << ": queue=" << a
             << " priority-queue=" << b
             << " comparison=" << (a == b ? "MATCH" : "DIFFER") << '\n';
    }
    return 0;
}