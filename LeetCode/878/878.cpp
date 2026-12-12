#include <bits/stdc++.h>
using namespace std;
class Solution {
    static constexpr long long mod = 1000000007LL;
public:
    int nthMagicalBinarySearch(int n, int a, int b) {
        long long lcm = static_cast<long long>(a / gcd(a, b)) * b;
        long long low = 1, high = static_cast<long long>(n) * min(a, b);
        while (low < high) {
            long long mid = low + (high - low) / 2;
            long long count = mid / a + mid / b - mid / lcm;
            if (count >= n) high = mid;
            else low = mid + 1;
        }
        return static_cast<int>(low % mod);
    }
    int nthMagicalByPeriod(int n, int a, int b) {
        long long lcm = static_cast<long long>(a / gcd(a, b)) * b;
        long long perPeriod = lcm / a + lcm / b - 1;
        long long cycles = (n - 1LL) / perPeriod;
        int offset = static_cast<int>((n - 1LL) % perPeriod);
        vector<long long> values;
        for (long long x = a; x <= lcm; x += a) values.push_back(x);
        for (long long x = b; x <= lcm; x += b) values.push_back(x);
        sort(values.begin(), values.end());
        values.erase(unique(values.begin(), values.end()), values.end());
        return static_cast<int>((cycles * lcm + values[offset]) % mod);
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<array<int, 3>> tests = {{1, 2, 3}, {4, 2, 3}, {5, 2, 4}, {1000000000, 40000, 40000}};
    Solution solution;
    for (auto test : tests)
        cout << "Binary search: " << solution.nthMagicalBinarySearch(test[0], test[1], test[2])
             << ", Period: " << solution.nthMagicalByPeriod(test[0], test[1], test[2]) << '\n';
    return 0;
}