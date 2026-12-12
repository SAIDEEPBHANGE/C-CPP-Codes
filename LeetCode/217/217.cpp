#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool containsDuplicateSort(vector<int> a) {
        sort(a.begin(),a.end());
        for(int i=1;i<(int)a.size();++i) if(a[i]==a[i-1])return true;
        return false;
    }
    bool containsDuplicateHash(vector<int>& a) {
        unordered_set<int> s;
        for(int x:a) if(!s.insert(x).second)return true;
        return false;
    }
};
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    vector<vector<int>> tests={{1,2,3,1},{1,2,3,4},{1,1,1,3,3,4,3,2,4,2},{}};
    Solution s; cout<<"217 Contains Duplicate\n";
    for(size_t i=0;i<tests.size();++i) {
        bool a=s.containsDuplicateSort(tests[i]),b=s.containsDuplicateHash(tests[i]);
        cout<<"Case "<<i+1<<" sort="<<a<<" hash="<<b<<" MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}