#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMinBinary(vector<int>& nums) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] > nums[hi]) lo = mid + 1;
            else if (nums[mid] < nums[hi]) hi = mid;
            else --hi;
        }
        return nums[lo];
    }
    int findMinLinear(vector<int>& nums) {
        int best = nums[0];
        for (int x : nums) best = min(best, x);
        return best;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<vector<int>> tests = {{1,3,5}, {2,2,2,0,1}, {4,5,6,7,0,1,4}, {11,13,15,17}};
    Solution s;
    cout << "154 Find Minimum in Rotated Sorted Array II\n";
    for (size_t i = 0; i < tests.size(); ++i) {
        int a = s.findMinBinary(tests[i]);
        int b = s.findMinLinear(tests[i]);
        cout << "Case " << i + 1 << " binary=" << a << " linear=" << b
             << " MATCH=" << (a == b ? "YES" : "NO") << '\n';
    }
}