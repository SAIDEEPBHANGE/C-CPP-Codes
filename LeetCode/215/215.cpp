#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findKthLargestHeap(vector<int>& a,int k) {
        priority_queue<int,vector<int>,greater<int>> q;
        for(int x:a){q.push(x);if(q.size()>(size_t)k)q.pop();}
        return q.top();
    }
    int findKthLargestSort(vector<int> a,int k) {
        sort(a.begin(),a.end(),greater<int>());
        return a[k-1];
    }
};
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    vector<pair<vector<int>,int>> tests={{{3,2,1,5,6,4},2},{{3,2,3,1,2,4,5,5,6},4},{{1},1},{{7,6,5,4,3},3}};
    Solution s; cout<<"215 Kth Largest Element\n";
    for(size_t i=0;i<tests.size();++i) {
        int a=s.findKthLargestHeap(tests[i].first,tests[i].second),b=s.findKthLargestSort(tests[i].first,tests[i].second);
        cout<<"Case "<<i+1<<" heap="<<a<<" sort="<<b<<" MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}