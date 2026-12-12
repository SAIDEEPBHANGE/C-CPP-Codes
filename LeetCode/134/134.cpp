#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 int greedy(vector<int>&g,vector<int>&c){long long total=0,tank=0;int start=0;for(int i=0;i<g.size();++i){long long d=(long long)g[i]-c[i];total+=d;tank+=d;if(tank<0)tank=0,start=i+1;}return total<0?-1:start;}
 int tryEveryStart(vector<int>&g,vector<int>&c){for(int s=0;s<g.size();++s){long long tank=0;int k=0;while(k<g.size()&&tank+g[(s+k)%g.size()]>=c[(s+k)%g.size()]){tank+=g[(s+k)%g.size()]-c[(s+k)%g.size()];++k;}if(k==g.size())return s;}return -1;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<pair<vector<int>,vector<int>>>tests={{{1,2,3,4,5},{3,4,5,1,2}},{{2,3,4},{3,4,3}},{{5},{4}}};Solution s;for(auto&[g,c]:tests)cout<<"greedy="<<s.greedy(g,c)<<" exhaustive="<<s.tryEveryStart(g,c)<<"\n";}
