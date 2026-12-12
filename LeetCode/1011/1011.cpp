#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool feasible(const vector<int>& weights, int days, int capacity) {
        int needed = 1, load = 0;
        for (int weight : weights) {
            if (weight > capacity) return false;
            if (load + weight > capacity) {
                ++needed;
                load = weight;
            } else {
                load += weight;
            }
        }
        return needed <= days;
    }
public:
    int shipWithinDaysBinary(const vector<int>& weights, int days) {
        int low = *max_element(weights.begin(), weights.end());
        int high = accumulate(weights.begin(), weights.end(), 0);
        while (low < high) {
            int mid = low + (high - low) / 2;
            if (feasible(weights, days, mid)) high = mid;
            else low = mid + 1;
        }
        return low;
    }
    int shipWithinDaysLinear(const vector<int>& weights, int days) {
        int low = *max_element(weights.begin(), weights.end());
        int high = accumulate(weights.begin(), weights.end(), 0);
        for (int capacity = low; capacity <= high; ++capacity) {
            if (feasible(weights, days, capacity)) return capacity;
        }
        return -1;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<pair<vector<int>, int>> tests = {
        {{1,2,3,4,5,6,7,8,9,10}, 5},
        {{3,2,2,4,1,4}, 3},
        {{1,2,3,1,1}, 4},
        {{5,5,5,5}, 1}
    };
    cout << "1011 Capacity To Ship Packages Within D Days\n";
    for (int i = 0; i < (int)tests.size(); ++i) {
        Solution solution;
        int a = solution.shipWithinDaysBinary(tests[i].first, tests[i].second);
        int b = solution.shipWithinDaysLinear(tests[i].first, tests[i].second);
        cout << "Test " << i + 1 << ": binary=" << a
             << " linear=" << b
             << " comparison=" << (a == b ? "MATCH" : "DIFFER") << '\n';
    }
    return 0;
}