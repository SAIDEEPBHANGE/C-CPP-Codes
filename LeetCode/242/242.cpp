#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isAnagramSort(string s,string t) {sort(s.begin(),s.end());sort(t.begin(),t.end());return s==t;}
    bool isAnagramCount(string s,string t) {
        if(s.size()!=t.size())return false;
        array<int,26>a{}; for(char c:s)++a[c-'a'];
        for(char c:t)if(--a[c-'a']<0)return false;
        return true;
    }
};
int main() {
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<pair<string,string>> tests={{"anagram","nagaram"},{"rat","car"},{"",""},{"aabb","abca"}};
    Solution s;cout<<"242 Valid Anagram\n";
    for(size_t i=0;i<tests.size();++i) {
        bool a=s.isAnagramSort(tests[i].first,tests[i].second),b=s.isAnagramCount(tests[i].first,tests[i].second);
        cout<<"Case "<<i+1<<" sort="<<a<<" count="<<b<<" MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}