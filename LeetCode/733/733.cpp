#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> floodFillDFS(vector<vector<int>> image, int sr, int sc, int color) {
        int original = image[sr][sc];
        if (original == color) return image;
        int rows = static_cast<int>(image.size()), cols = static_cast<int>(image[0].size());
        function<void(int, int)> fill = [&](int r, int c) {
            if (r < 0 || r >= rows || c < 0 || c >= cols || image[r][c] != original) return;
            image[r][c] = color;
            fill(r + 1, c); fill(r - 1, c); fill(r, c + 1); fill(r, c - 1);
        };
        fill(sr, sc);
        return image;
    }
    vector<vector<int>> floodFillBFS(vector<vector<int>> image, int sr, int sc, int color) {
        int original = image[sr][sc];
        if (original == color) return image;
        int rows = static_cast<int>(image.size()), cols = static_cast<int>(image[0].size());
        queue<pair<int, int>> q;
        q.push({sr, sc});
        image[sr][sc] = color;
        const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && image[nr][nc] == original) {
                    image[nr][nc] = color;
                    q.push({nr, nc});
                }
            }
        }
        return image;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    struct Test { vector<vector<int>> image; int r, c, color; };
    vector<Test> tests = {
        {{{1, 1, 1}, {1, 1, 0}, {1, 0, 1}}, 1, 1, 2},
        {{{0, 0, 0}, {0, 0, 0}}, 0, 0, 0},
        {{{0, 0}, {0, 1}}, 1, 1, 2}
    };
    Solution solution;
    auto printImage = [](const vector<vector<int>>& image) {
        for (const auto& row : image) {
            for (int value : row) cout << value << ' ';
            cout << "| ";
        }
    };
    for (auto test : tests) {
        auto a = solution.floodFillDFS(test.image, test.r, test.c, test.color);
        auto b = solution.floodFillBFS(test.image, test.r, test.c, test.color);
        cout << "DFS: ";
        printImage(a);
        cout << "BFS: ";
        printImage(b);
        cout << '\n';
    }
    return 0;
}