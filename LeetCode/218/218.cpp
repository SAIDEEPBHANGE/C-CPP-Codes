#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> getSkylineSweep(vector<vector<int>>& b) {
        vector<pair<int,int>> p;
        for(auto&x:b){p.push_back({x[0],-x[2]});p.push_back({x[1],x[2]});}
        sort(p.begin(),p.end()); multiset<int> h; h.insert(0);
        vector<vector<int>> a; int prev=0;
        for(auto&q:p) {
            if(q.second<0)h.insert(-q.second);
            else h.erase(h.find(q.second));
            int cur=*h.rbegin();
            if(cur!=prev){a.push_back({q.first,cur});prev=cur;}
        }
        return a;
    }
    vector<vector<int>> getSkylineHeap(vector<vector<int>>& b) {
        vector<pair<int,int>> e;
        for(auto&x:b){e.push_back({x[0],-x[2]});e.push_back({x[1],x[2]});}
        sort(e.begin(),e.end());
        priority_queue<pair<int,int>> live; vector<vector<int>> a; size_t i=0;
        while(i<e.size()) {
            int x=e[i].first;
            while(i<e.size()&&e[i].first==x){if(e[i].second<0)live.push({-e[i].second,x});++i;}
            while(!live.empty()&&live.top().second<x)live.pop();
            int cur=live.empty()?0:live.top().first;
            if(a.empty()||a.back()[1]!=cur)a.push_back({x,cur});
        }
        return a;
    }
};
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    vector<vector<vector<int>>> tests={{{2,9,10},{3,7,15},{5,12,12},{15,20,10},{19,24,8}},{{0,2,3},{2,5,3}},{}};
    Solution s; cout<<"218 Skyline Problem\n";
    for(size_t i=0;i<tests.size();++i) {
        auto a=s.getSkylineSweep(tests[i]),b=s.getSkylineHeap(tests[i]);
        cout<<"Case "<<i+1<<" sweep=";for(auto&p:a)cout<<"["<<p[0]<<","<<p[1]<<"]";
        cout<<" heap=";for(auto&p:b)cout<<"["<<p[0]<<","<<p[1]<<"]";
        cout<<" MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}