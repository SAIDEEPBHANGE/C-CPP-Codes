#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int shortestSubarrayDeque(vector<int> nums, int k) {
        int n = static_cast<int>(nums.size()), answer = n + 1;
        vector<long long> prefix(n + 1);
        for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + nums[i];
        deque<int> candidates;
        for (int i = 0; i <= n; ++i) {
            while (!candidates.empty() && prefix[i] - prefix[candidates.front()] >= k) {
                answer = min(answer, i - candidates.front());
                candidates.pop_front();
            }
            while (!candidates.empty() && prefix[i] <= prefix[candidates.back()])
                candidates.pop_back();
            candidates.push_back(i);
        }
        return answer == n + 1 ? -1 : answer;
    }
    int shortestSubarrayFenwick(vector<int> nums, int k) {
        int n = static_cast<int>(nums.size()), answer = n + 1;
        vector<long long> prefix(n + 1);
        for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + nums[i];
        vector<long long> coords = prefix;
        sort(coords.begin(), coords.end());
        coords.erase(unique(coords.begin(), coords.end()), coords.end());
        vector<int> bit(coords.size() + 1, -1);
        auto update = [&](int index, int value) {
            for (; index < static_cast<int>(bit.size()); index += index & -index)
                bit[index] = max(bit[index], value);
        };
        auto query = [&](int index) {
            int latest = -1;
            for (; index > 0; index -= index & -index) latest = max(latest, bit[index]);
            return latest;
        };
        auto rankOf = [&](long long value) {
            return static_cast<int>(lower_bound(coords.begin(), coords.end(), value) - coords.begin()) + 1;
        };
        update(rankOf(prefix[0]), 0);
        for (int i = 1; i <= n; ++i) {
            int countAtMost = static_cast<int>(upper_bound(coords.begin(), coords.end(), prefix[i] - k) - coords.begin());
            int start = query(countAtMost);
            if (start >= 0) answer = min(answer, i - start);
            update(rankOf(prefix[i]), i);
        }
        return answer == n + 1 ? -1 : answer;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<pair<vector<int>, int>> tests = {
        {{1}, 1},
        {{1, 2}, 4},
        {{2, -1, 2}, 3},
        {{84, -37, 32, 40, 95}, 167}
    };
    Solution solution;
    for (auto test : tests)
        cout << "Deque: " << solution.shortestSubarrayDeque(test.first, test.second)
             << ", Fenwick: " << solution.shortestSubarrayFenwick(test.first, test.second) << '\n';
    return 0;
}