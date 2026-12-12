#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> smallestRangeHeap(vector<vector<int>> nums) {
        using Item = tuple<int, int, int>;
        priority_queue<Item, vector<Item>, greater<Item>> heap;
        int currentMax = INT_MIN;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            heap.push({nums[i][0], i, 0});
            currentMax = max(currentMax, nums[i][0]);
        }
        int bestLeft = get<0>(heap.top()), bestRight = currentMax;
        while (true) {
            auto [value, listIndex, elementIndex] = heap.top();
            heap.pop();
            if (currentMax - value < bestRight - bestLeft ||
                (currentMax - value == bestRight - bestLeft && value < bestLeft)) {
                bestLeft = value;
                bestRight = currentMax;
            }
            if (elementIndex + 1 == static_cast<int>(nums[listIndex].size())) break;
            int next = nums[listIndex][elementIndex + 1];
            heap.push({next, listIndex, elementIndex + 1});
            currentMax = max(currentMax, next);
        }
        return {bestLeft, bestRight};
    }
    vector<int> smallestRangeWindow(vector<vector<int>> nums) {
        vector<tuple<int, int>> values;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i)
            for (int value : nums[i]) values.push_back({value, i});
        sort(values.begin(), values.end());
        vector<int> count(nums.size());
        int covered = 0, left = 0;
        long long bestWidth = LLONG_MAX;
        vector<int> answer;
        for (int right = 0; right < static_cast<int>(values.size()); ++right) {
            int listIndex = get<1>(values[right]);
            if (count[listIndex]++ == 0) ++covered;
            while (covered == static_cast<int>(nums.size())) {
                int lo = get<0>(values[left]), hi = get<0>(values[right]);
                if (static_cast<long long>(hi) - lo < bestWidth ||
                    (static_cast<long long>(hi) - lo == bestWidth && (answer.empty() || lo < answer[0]))) {
                    bestWidth = static_cast<long long>(hi) - lo;
                    answer = {lo, hi};
                }
                if (--count[get<1>(values[left])] == 0) --covered;
                ++left;
            }
        }
        return answer;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<vector<vector<int>>> tests = {
        {{4, 10, 15, 24, 26}, {0, 9, 12, 20}, {5, 18, 22, 30}},
        {{1, 2, 3}, {1, 2, 3}, {1, 2, 3}},
        {{1}, {2}, {3}}
    };
    Solution solution;
    for (auto test : tests) {
        auto a = solution.smallestRangeHeap(test);
        auto b = solution.smallestRangeWindow(test);
        cout << "Heap: [" << a[0] << ", " << a[1] << "], Window: ["
             << b[0] << ", " << b[1] << "]\n";
    }
    return 0;
}