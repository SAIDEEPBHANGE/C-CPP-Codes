#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCostDP(vector<int> cost) {
        int n = static_cast<int>(cost.size());
        vector<int> dp(n + 1);
        for (int i = 2; i <= n; ++i)
            dp[i] = min(dp[i - 1] + cost[i - 1], dp[i - 2] + cost[i - 2]);
        return dp[n];
    }
    int minCostConstantSpace(vector<int> cost) {
        int twoSteps = 0, oneStep = 0;
        for (int i = 2; i <= static_cast<int>(cost.size()); ++i) {
            int current = min(oneStep + cost[i - 1], twoSteps + cost[i - 2]);
            twoSteps = oneStep;
            oneStep = current;
        }
        return oneStep;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<vector<int>> tests = {{10, 15, 20}, {1, 100, 1, 1, 1, 100, 1, 1, 100, 1}, {0, 0, 0}};
    Solution solution;
    for (auto test : tests)
        cout << "DP: " << solution.minCostDP(test)
             << ", Constant space: " << solution.minCostConstantSpace(test) << '\n';
    return 0;
}