#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int lastStoneWeightHeap(vector<int> stones) {
        priority_queue<int> heap(stones.begin(), stones.end());
        while (heap.size() > 1) {
            int a = heap.top(); heap.pop();
            int b = heap.top(); heap.pop();
            if (a != b) heap.push(a - b);
        }
        return heap.empty() ? 0 : heap.top();
    }
    int lastStoneWeightMultiset(vector<int> stones) {
        multiset<int> values(stones.begin(), stones.end());
        while (values.size() > 1) {
            auto a = prev(values.end()); int x = *a; values.erase(a);
            auto b = prev(values.end()); int y = *b; values.erase(b);
            if (x != y) values.insert(x - y);
        }
        return values.empty() ? 0 : *values.rbegin();
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<vector<int>> tests = {{2,7,4,1,8,1}, {1}, {1,1}, {2,2,4,4,8,8}};
    cout << "1046 Last Stone Weight\n";
    for (int i = 0; i < (int)tests.size(); ++i) {
        Solution solution;
        int a = solution.lastStoneWeightHeap(tests[i]);
        int b = solution.lastStoneWeightMultiset(tests[i]);
        cout << "Test " << i + 1 << ": heap=" << a
             << " multiset=" << b
             << " comparison=" << (a == b ? "MATCH" : "DIFFER") << '\n';
    }
    return 0;
}