#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxChunksStack(vector<int> arr) {
        vector<int> maxima;
        for (int value : arr) {
            if (maxima.empty() || value >= maxima.back()) {
                maxima.push_back(value);
            } else {
                int mergedMax = maxima.back();
                while (!maxima.empty() && maxima.back() > value) maxima.pop_back();
                maxima.push_back(mergedMax);
            }
        }
        return static_cast<int>(maxima.size());
    }
    int maxChunksPrefixSuffix(vector<int> arr) {
        int n = static_cast<int>(arr.size());
        if (n == 0) return 0;
        vector<int> prefixMax(n), suffixMin(n);
        for (int i = 0; i < n; ++i)
            prefixMax[i] = i == 0 ? arr[i] : max(prefixMax[i - 1], arr[i]);
        for (int i = n - 1; i >= 0; --i)
            suffixMin[i] = i == n - 1 ? arr[i] : min(suffixMin[i + 1], arr[i]);
        int chunks = 1;
        for (int i = 0; i + 1 < n; ++i)
            if (prefixMax[i] <= suffixMin[i + 1]) ++chunks;
        return chunks;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<vector<int>> tests = {{5, 4, 3, 2, 1}, {2, 1, 3, 4, 4}, {1, 1, 0, 0, 1}};
    Solution solution;
    for (auto test : tests)
        cout << "Stack: " << solution.maxChunksStack(test)
             << ", Prefix/suffix: " << solution.maxChunksPrefixSuffix(test) << '\n';
    return 0;
}