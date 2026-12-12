#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> kthLargestHeap(vector<int> initial, int k, const vector<int>& additions) {
        priority_queue<int, vector<int>, greater<int>> heap;
        for (int value : initial) {
            heap.push(value);
            if (static_cast<int>(heap.size()) > k) heap.pop();
        }
        vector<int> answer;
        for (int value : additions) {
            heap.push(value);
            if (static_cast<int>(heap.size()) > k) heap.pop();
            answer.push_back(static_cast<int>(heap.size()) < k ? -1 : heap.top());
        }
        return answer;
    }
    vector<int> kthLargestSorting(vector<int> initial, int k, const vector<int>& additions) {
        vector<int> answer;
        for (int value : additions) {
            initial.push_back(value);
            sort(initial.begin(), initial.end(), greater<int>());
            answer.push_back(static_cast<int>(initial.size()) < k ? -1 : initial[k - 1]);
        }
        return answer;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    struct Test { int k; vector<int> initial, additions; };
    vector<Test> tests = {
        {3, {4, 5, 8, 2}, {3, 5, 10, 9, 4}},
        {1, { -2 }, { -3, 0, 2 }},
        {2, {1}, {5, 2, 4}}
    };
    Solution solution;
    for (const auto& test : tests) {
        auto a = solution.kthLargestHeap(test.initial, test.k, test.additions);
        auto b = solution.kthLargestSorting(test.initial, test.k, test.additions);
        cout << "Heap: ";
        for (int x : a) cout << x << ' ';
        cout << "| Sorting: ";
        for (int x : b) cout << x << ' ';
        cout << '\n';
    }
    return 0;
}