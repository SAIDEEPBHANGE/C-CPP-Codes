#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int superEggDropCoverage(int eggs, int floors) {
        vector<long long> covered(eggs + 1);
        int moves = 0;
        while (covered[eggs] < floors) {
            ++moves;
            for (int e = eggs; e >= 1; --e)
                covered[e] = covered[e] + covered[e - 1] + 1;
        }
        return moves;
    }
    int superEggDropBinaryCoverage(int eggs, int floors) {
        auto enough = [&](int moves) {
            long long total = 0, ways = 1;
            for (int broken = 1; broken <= eggs && broken <= moves; ++broken) {
                ways = ways * (moves - broken + 1) / broken;
                total += ways;
                if (total >= floors) return true;
            }
            return total >= floors;
        };
        int low = 0, high = floors;
        while (low < high) {
            int mid = low + (high - low) / 2;
            if (enough(mid)) high = mid;
            else low = mid + 1;
        }
        return low;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<pair<int, int>> tests = {{1, 2}, {2, 6}, {3, 14}, {2, 100}};
    Solution solution;
    for (auto test : tests)
        cout << "Coverage DP: " << solution.superEggDropCoverage(test.first, test.second)
             << ", Binary coverage: " << solution.superEggDropBinaryCoverage(test.first, test.second) << '\n';
    return 0;
}