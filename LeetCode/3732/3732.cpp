#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    // Approach 1: Sorting - O(n log n)
    long long maxProductSorting(vector<int>& nums) {
        sort(nums.begin(), nums.end(), [](int a, int b) {
            return abs(1LL * a) > abs(1LL * b);
        });
        long long first = abs(1LL * nums[0]);
        long long second = abs(1LL * nums[1]);
        return first * second * 100000LL;
    }
    // Approach 2: Single Traversal - O(n)
    long long maxProductOptimal(vector<int>& nums) {
        long long first = 0, second = 0;
        for (int num : nums) {
            long long val = abs(1LL * num);
            if (val >= first) {
                second = first;
                first = val;
            }
            else if (val > second) {
                second = val;
            }
        }
        return first * second * 100000LL;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    Solution sol;
    vector<vector<int>> testCases = {
        {1, 2, 3, 4},
        {-5, -10, 3, 2},
        {-100, 50, 20, -30},
        {0, 0, 0},
        {10, -10, 5, -5},
        {INT_MIN, INT_MAX, 10}
    };
    cout << "Comparing Sorting vs Optimal Approach\n";
    cout << "======================================\n";
    for (int i = 0; i < testCases.size(); i++) {
        vector<int> nums1 = testCases[i];
        vector<int> nums2 = testCases[i];
        long long sortingResult = sol.maxProductSorting(nums1);
        long long optimalResult = sol.maxProductOptimal(nums2);
        cout << "\nTest Case " << i + 1 << ": ";
        for (int num : testCases[i]) {
            cout << num << " ";
        }
        cout << "\nSorting Approach : " << sortingResult;
        cout << "\nOptimal Approach : " << optimalResult;
        cout << "\nStatus           : "
             << (sortingResult == optimalResult ? "PASS" : "FAIL")
             << "\n";
    }
    return 0;
}