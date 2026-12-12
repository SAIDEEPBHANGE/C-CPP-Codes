#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> findItineraryHierholzer(vector<vector<string>>& tickets) {
        unordered_map<string,multiset<string>> g;
        for(auto&t:tickets)g[t[0]].insert(t[1]);
        vector<string> ans;
        function<void(string)> go=[&](string u){while(!g[u].empty()){auto v=g[u].begin();g[u].erase(v);go(*v);}ans.push_back(u);};
        go("JFK");reverse(ans.begin(),ans.end());return ans;
    }
    vector<string> findItinerarySortedDFS(vector<vector<string>>& tickets) {
        map<string,priority_queue<string,vector<string>,greater<string>>> g;
        for(auto&t:tickets)g[t[0]].push(t[1]);
        vector<string> ans;
        function<void(string)> go=[&](string u){while(!g[u].empty()){string v=g[u].top();g[u].pop();go(v);}ans.push_back(u);};
        go("JFK");reverse(ans.begin(),ans.end());return ans;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<vector<vector<string>>> tests={
        {{{"MUC","LHR"},{"JFK","MUC"},{"SFO","SJC"},{"LHR","SFO"}}},
        {{{"JFK","SFO"},{"JFK","ATL"},{"SFO","ATL"},{"ATL","JFK"},{"ATL","SFO"}}}
    };
    Solution s;cout<<"332 Reconstruct Itinerary\n";
    for(size_t i=0;i<tests.size();++i){auto a=s.findItineraryHierholzer(tests[i]),b=s.findItinerarySortedDFS(tests[i]);cout<<"Case "<<i+1<<" multiset=";for(auto&x:a)cout<<x<<' ';cout<<"priority=";for(auto&x:b)cout<<x<<' ';cout<<"MATCH="<<(a==b?"YES":"NO")<<'\n';}
}