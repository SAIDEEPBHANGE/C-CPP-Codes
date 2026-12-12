#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 vector<vector<int>> sortedMerge(vector<vector<int>>v){sort(v.begin(),v.end());vector<vector<int>>o;for(auto x:v)if(o.empty()||o.back()[1]<x[0])o.push_back(x);else o.back()[1]=max(o.back()[1],x[1]);return o;}
 vector<vector<int>> repeatedMerge(vector<vector<int>>v){bool changed=true;while(changed){changed=false;for(int i=0;i<v.size()&&!changed;++i)for(int j=i+1;j<v.size();++j)if(v[i][0]<=v[j][1]&&v[j][0]<=v[i][1]){v[i]={min(v[i][0],v[j][0]),max(v[i][1],v[j][1])};v.erase(v.begin()+j);changed=true;break;}}sort(v.begin(),v.end());return v;}
};
void show(vector<vector<int>>v){for(auto x:v)cout<<"["<<x[0]<<","<<x[1]<<"]";}
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<vector<vector<int>>>tests={{{1,3},{2,6},{8,10},{15,18}},{{1,4},{4,5}},{{1,2}}};Solution s;for(auto v:tests){auto a=s.sortedMerge(v),b=s.repeatedMerge(v);cout<<"sort-merge=";show(a);cout<<" pairwise-merge=";show(b);cout<<" match="<<(a==b?"yes":"no")<<"\n";}}
