#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMaximizedCapital(int k,int w,vector<int>& profits,vector<int>& capital) {
        int n=profits.size();
        vector<pair<int,int>> projects;
        for(int i=0;i<n;++i)projects.push_back({capital[i],profits[i]});
        sort(projects.begin(),projects.end());
        priority_queue<int> pq;
        int pos=0;
        for(int i=0;i<k;++i){
            while(pos<n&&projects[pos].first<=w)pq.push(projects[pos++].second);
            if(pq.empty())break;
            w+=pq.top();pq.pop();
        }
        return w;
    }
    int findMaximizedCapitalSorting(int k,int w,vector<int>& profits,vector<int>& capital) {
        int n=profits.size();
        vector<pair<int,int>> projects;
        for(int i=0;i<n;++i)projects.push_back({capital[i],profits[i]});
        sort(projects.begin(),projects.end());
        vector<bool> used(n,false);
        for(int step=0;step<k;++step){
            int best=-1,bestIndex=-1;
            for(int i=0;i<n;++i)if(!used[i]&&projects[i].first<=w&&projects[i].second>best)
                best=projects[i].second,bestIndex=i;
            if(bestIndex==-1)break;
            used[bestIndex]=true;w+=best;
        }
        return w;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s;
    vector<tuple<int,int,vector<int>,vector<int>>> tests={
        {2,0,{1,2,3},{0,1,1}},
        {3,0,{1,2,3},{0,1,2}},
        {1,0,{1,2,3},{1,1,2}},
        {2,1,{100,1,1},{1,0,1}}
    };
    cout<<"Problem 502 - IPO\n";
    for(int i=0;i<(int)tests.size();++i){
        auto [k,w,p,c]=tests[i];
        int a=s.findMaximizedCapital(k,w,p,c),b=s.findMaximizedCapitalSorting(k,w,p,c);
        cout<<"Case "<<i+1<<": heap="<<a<<", sorting="<<b<<" match="<<(a==b?"yes":"NO")<<'\n';
    }
}