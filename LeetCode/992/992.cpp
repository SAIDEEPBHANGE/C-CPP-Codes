#include <bits/stdc++.h>
using namespace std;
class Solution {
    int atMost(vector<int>& nums, int k) {
        if (k < 0) return 0;
        unordered_map<int, int> count;
        int distinct = 0, answer = 0;
        for (int left = 0, right = 0; right < (int)nums.size(); ++right) {
            if (count[nums[right]]++ == 0) ++distinct;
            while (distinct > k) {
                if (--count[nums[left]] == 0) --distinct;
                ++left;
            }
            answer += right - left + 1;
        }
        return answer;
    }
    int atMostFast(vector<int>& nums, int k) {
        if (k < 0) return 0;
        vector<int> freq(200001, 0);
        int distinct = 0, answer = 0, left = 0;
        for (int right = 0; right < (int)nums.size(); ++right) {
            int positive = nums[right] + 100000;
            if (freq[positive]++ == 0) ++distinct;
            while (distinct > k) {
                int old = nums[left++] + 100000;
                if (--freq[old] == 0) --distinct;
            }
            answer += right - left + 1;
        }
        return answer;
    }
public:
    int subarraysWithKDistinctA(vector<int>& nums, int k) {
        return atMost(nums, k) - atMost(nums, k - 1);
    }
    int subarraysWithKDistinctB(vector<int>& nums, int k) {
        return atMostFast(nums, k) - atMostFast(nums, k - 1);
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<pair<vector<int>, int>> tests = {
        {{1, 2, 1, 2, 3}, 2},
        {{1, 2, 1, 1, 3}, 2},
        {{1, 2, 1, 2, 3}, 1},
        {{1, 1, 1}, 1}
    };
    cout << "992 Subarrays with K Different Integers\n";
    for (int i = 0; i < (int)tests.size(); ++i) {
        Solution solution;
        int a = solution.subarraysWithKDistinctA(tests[i].first, tests[i].second);
        int b = solution.subarraysWithKDistinctB(tests[i].first, tests[i].second);
        cout << "Test " << i + 1 << ": sliding-unordered=" << a
             << " sliding-array=" << b
             << " comparison=" << (a == b ? "MATCH" : "DIFFER") << '\n';
    }
    return 0;
}