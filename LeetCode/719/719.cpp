#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int smallestDistanceBinarySearch(vector<int> nums, int k) {
        sort(nums.begin(), nums.end());
        int low = 0, high = nums.back() - nums.front();
        while (low < high) {
            int mid = low + (high - low) / 2;
            long long pairs = 0;
            for (int left = 0, right = 0; right < static_cast<int>(nums.size()); ++right) {
                while (nums[right] - nums[left] > mid) ++left;
                pairs += right - left;
            }
            if (pairs >= k) high = mid;
            else low = mid + 1;
        }
        return low;
    }
    int smallestDistanceBruteForce(vector<int> nums, int k) {
        vector<int> distances;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i)
            for (int j = i + 1; j < static_cast<int>(nums.size()); ++j)
                distances.push_back(abs(nums[i] - nums[j]));
        sort(distances.begin(), distances.end());
        return distances[k - 1];
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<pair<vector<int>, int>> tests = {
        {{1, 3, 1}, 1},
        {{1, 6, 1}, 3},
        {{9, 10, 7, 10, 6}, 2}
    };
    Solution solution;
    for (auto test : tests)
        cout << "Binary search: " << solution.smallestDistanceBinarySearch(test.first, test.second)
             << ", Brute force: " << solution.smallestDistanceBruteForce(test.first, test.second) << '\n';
    return 0;
}