#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int carFleetByTime(int target, vector<int> position, vector<int> speed) {
        vector<pair<int, int>> cars;
        for (int i = 0; i < static_cast<int>(position.size()); ++i)
            cars.push_back({position[i], speed[i]});
        sort(cars.begin(), cars.end(), greater<pair<int, int>>());
        int fleets = 0;
        double slowestArrival = -1.0;
        for (auto [pos, velocity] : cars) {
            double arrival = static_cast<double>(target - pos) / velocity;
            if (arrival > slowestArrival) {
                ++fleets;
                slowestArrival = arrival;
            }
        }
        return fleets;
    }
    int carFleetStack(int target, vector<int> position, vector<int> speed) {
        vector<pair<int, int>> cars;
        for (int i = 0; i < static_cast<int>(position.size()); ++i)
            cars.push_back({position[i], speed[i]});
        sort(cars.begin(), cars.end());
        vector<double> fleetTimes;
        for (auto it = cars.rbegin(); it != cars.rend(); ++it) {
            auto [pos, velocity] = *it;
            double arrival = static_cast<double>(target - pos) / velocity;
            if (fleetTimes.empty() || arrival > fleetTimes.back()) fleetTimes.push_back(arrival);
        }
        return static_cast<int>(fleetTimes.size());
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    struct Test { int target; vector<int> position, speed; };
    vector<Test> tests = {
        {12, {10, 8, 0, 5, 3}, {2, 4, 1, 1, 3}},
        {10, {3}, {3}},
        {100, {0, 2, 4}, {4, 2, 1}}
    };
    Solution solution;
    for (auto test : tests)
        cout << "Arrival scan: " << solution.carFleetByTime(test.target, test.position, test.speed)
             << ", Stack: " << solution.carFleetStack(test.target, test.position, test.speed) << '\n';
    return 0;
}