#include <bits/stdc++.h>
using namespace std;
class Solution {
    string compress(string s) {
        string result;
        for (char c : s) if (result.empty() || result.back() != c) result += c;
        return result;
    }
public:
    int strangePrinterDP(string input) {
        string s = compress(input);
        int n = static_cast<int>(s.size());
        if (!n) return 0;
        vector<vector<int>> dp(n, vector<int>(n));
        for (int i = n - 1; i >= 0; --i) {
            dp[i][i] = 1;
            for (int j = i + 1; j < n; ++j) {
                dp[i][j] = dp[i + 1][j] + 1;
                for (int k = i + 1; k <= j; ++k)
                    if (s[i] == s[k])
                        dp[i][j] = min(dp[i][j], (k == i + 1 ? 0 : dp[i + 1][k - 1]) + dp[k][j]);
            }
        }
        return dp[0][n - 1];
    }
    int strangePrinterMemo(string input) {
        string s = compress(input);
        int n = static_cast<int>(s.size());
        vector<vector<int>> memo(n, vector<int>(n, -1));
        function<int(int, int)> solve = [&](int left, int right) -> int {
            if (left > right) return 0;
            int& answer = memo[left][right];
            if (answer != -1) return answer;
            answer = solve(left + 1, right) + 1;
            for (int k = left + 1; k <= right; ++k)
                if (s[left] == s[k])
                    answer = min(answer, solve(left + 1, k - 1) + solve(k, right));
            return answer;
        };
        return solve(0, n - 1);
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<string> tests = {"aaabbb", "aba", "abcabc"};
    Solution solution;
    for (const string& test : tests)
        cout << "DP: " << solution.strangePrinterDP(test)
             << ", Memoized: " << solution.strangePrinterMemo(test) << '\n';
    return 0;
}