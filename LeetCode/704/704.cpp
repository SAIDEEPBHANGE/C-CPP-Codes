#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int searchIterative(vector<int> nums, int target) {
        int left = 0, right = static_cast<int>(nums.size()) - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (nums[mid] == target) return mid;
            if (nums[mid] < target) left = mid + 1;
            else right = mid - 1;
        }
        return -1;
    }
    int searchRecursive(vector<int> nums, int target) {
        function<int(int, int)> find = [&](int left, int right) -> int {
            if (left > right) return -1;
            int mid = left + (right - left) / 2;
            if (nums[mid] == target) return mid;
            return nums[mid] < target ? find(mid + 1, right) : find(left, mid - 1);
        };
        return find(0, static_cast<int>(nums.size()) - 1);
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<pair<vector<int>, int>> tests = {
        {{-1, 0, 3, 5, 9, 12}, 9},
        {{-1, 0, 3, 5, 9, 12}, 2},
        {{5}, 5}
    };
    Solution solution;
    for (auto test : tests)
        cout << "Iterative: " << solution.searchIterative(test.first, test.second)
             << ", Recursive: " << solution.searchRecursive(test.first, test.second) << '\n';
    return 0;
}