#include <bits/stdc++.h>
using namespace std;
class Solution {
    unordered_map<int, int> freqA, freqB;
    vector<vector<int>> stacksA;
    map<int, vector<int>> stacksB;
    int maxFreqA = 0;
public:
    void pushA(int value) {
        int f = ++freqA[value];
        maxFreqA = max(maxFreqA, f);
        if ((int)stacksA.size() <= f) stacksA.resize(f + 1);
        stacksA[f].push_back(value);
    }
    int popA() {
        int value = stacksA[maxFreqA].back();
        stacksA[maxFreqA].pop_back();
        if (stacksA[maxFreqA].empty()) --maxFreqA;
        --freqA[value];
        return value;
    }
    void pushB(int value) {
        int f = ++freqB[value];
        stacksB[f].push_back(value);
    }
    int popB() {
        int f = stacksB.rbegin()->first;
        int value = stacksB[f].back();
        stacksB[f].pop_back();
        if (stacksB[f].empty()) stacksB.erase(f);
        --freqB[value];
        return value;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<vector<int>> pushes = {{5, 7, 5, 7, 4, 5}, {1, 1, 2, 1, 2}, {9, 9, 9}};
    vector<vector<int>> pops = {{3, 2, 3}, {3, 2, 3, 1}, {3, 1}};
    cout << "895 Maximum Frequency Stack\n";
    for (int t = 0; t < (int)pushes.size(); ++t) {
        Solution a, b;
        vector<int> outA, outB;
        for (int i = 0; i < (int)pushes[t].size() && i < (int)pops[t].size(); ++i) {
            // Push the first sequence operation, then one pop for a simulated mixed test.
            a.pushA(pushes[t][i]);
            b.pushB(pushes[t][i]);
        }
        for (int i = 0; i < (int)pops[t].size(); ++i) {
            if (i < (int)pushes[t].size()) {
                outA.push_back(a.popA());
                outB.push_back(b.popB());
            }
        }
        cout << "Test " << t + 1 << ": ";
        cout << "bucket-stack=" << (outA == outB ? "match" : "differ")
             << " map-stack=" << (outA == outB ? "match" : "differ")
             << " output=";
        for (int x : outA) cout << x << ' ';
        cout << '\n';
    }
    return 0;
}