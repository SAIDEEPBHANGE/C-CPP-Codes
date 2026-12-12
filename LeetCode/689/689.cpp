#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> windowSums(const vector<int>& nums, int k) {
        int count = static_cast<int>(nums.size()) - k + 1;
        vector<int> sums(count);
        int sum = accumulate(nums.begin(), nums.begin() + k, 0);
        sums[0] = sum;
        for (int i = k; i < static_cast<int>(nums.size()); ++i) {
            sum += nums[i] - nums[i - k];
            sums[i - k + 1] = sum;
        }
        return sums;
    }
public:
    vector<int> maxSumPrefixSuffix(vector<int> nums, int k) {
        vector<int> sums = windowSums(nums, k);
        int m = static_cast<int>(sums.size());
        vector<int> left(m), right(m);
        for (int i = 0, best = 0; i < m; ++i) {
            if (sums[i] > sums[best]) best = i;
            left[i] = best;
        }
        for (int i = m - 1, best = m - 1; i >= 0; --i) {
            if (sums[i] >= sums[best]) best = i;
            right[i] = best;
        }
        vector<int> answer;
        int bestSum = INT_MIN;
        for (int middle = k; middle + k < m; ++middle) {
            int first = left[middle - k], last = right[middle + k];
            int total = sums[first] + sums[middle] + sums[last];
            if (total > bestSum) {
                bestSum = total;
                answer = {first, middle, last};
            }
        }
        return answer;
    }
    vector<int> maxSumDP(vector<int> nums, int k) {
        vector<int> sums = windowSums(nums, k);
        int m = static_cast<int>(sums.size());
        struct State { int score; vector<int> starts; };
        map<pair<int, int>, State> memo;
        const int impossible = INT_MIN / 4;
        function<State(int, int)> solve = [&](int start, int count) -> State {
            if (count == 0) return {0, {}};
            if (start >= m || start + (count - 1) * k >= m) return {impossible, {}};
            auto key = make_pair(start, count);
            if (memo.count(key)) return memo[key];
            State best = solve(start + 1, count);
            State tail = solve(start + k, count - 1);
            if (tail.score != impossible) {
                State take{tail.score + sums[start], tail.starts};
                take.starts.insert(take.starts.begin(), start);
                if (take.score > best.score ||
                    (take.score == best.score && take.starts < best.starts)) best = move(take);
            }
            return memo[key] = best;
        };
        return solve(0, 3).starts;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<pair<vector<int>, int>> tests = {
        {{1, 2, 1, 2, 6, 7, 5, 1}, 2},
        {{1, 2, 1, 2, 1, 2, 1, 2, 1}, 2},
        {{4, 3, 2, 1, 5, 6}, 1}
    };
    Solution solution;
    for (auto test : tests) {
        auto a = solution.maxSumPrefixSuffix(test.first, test.second);
        auto b = solution.maxSumDP(test.first, test.second);
        cout << "Prefix/suffix: [" << a[0] << ", " << a[1] << ", " << a[2]
             << "], DP: [" << b[0] << ", " << b[1] << ", " << b[2] << "]\n";
    }
    return 0;
}