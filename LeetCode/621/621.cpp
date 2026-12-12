#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int leastIntervalFormula(vector<char> tasks, int n) {
        if (tasks.empty()) return 0;
        vector<int> freq(26);
        for (char task : tasks) ++freq[task - 'A'];
        int highest = *max_element(freq.begin(), freq.end());
        int tied = count(freq.begin(), freq.end(), highest);
        return max(static_cast<int>(tasks.size()), (highest - 1) * (n + 1) + tied);
    }
    int leastIntervalSimulation(vector<char> tasks, int n) {
        if (tasks.empty()) return 0;
        vector<int> freq(26);
        for (char task : tasks) ++freq[task - 'A'];
        priority_queue<int> ready;
        for (int count : freq) if (count) ready.push(count);
        queue<pair<int, int>> cooling;
        int time = 0;
        while (!ready.empty() || !cooling.empty()) {
            ++time;
            if (!cooling.empty() && cooling.front().second == time) {
                ready.push(cooling.front().first);
                cooling.pop();
            }
            if (!ready.empty()) {
                int remaining = ready.top() - 1;
                ready.pop();
                if (remaining) cooling.push({remaining, time + n + 1});
            }
        }
        return time;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<pair<vector<char>, int>> tests = {
        {{'A', 'A', 'A', 'B', 'B', 'B'}, 2},
        {{'A', 'A', 'A', 'B', 'B', 'B'}, 0},
        {{'A', 'A', 'A', 'B', 'B', 'B'}, 3}
    };
    Solution solution;
    for (const auto& test : tests) {
        cout << "Formula: " << solution.leastIntervalFormula(test.first, test.second)
             << ", Simulation: " << solution.leastIntervalSimulation(test.first, test.second) << '\n';
    }
    return 0;
}