#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxEnvelopesSortDP(vector<vector<int>>& e) {
        sort(e.begin(),e.end(),[](auto&a,auto&b){return a[0]==b[0]?a[1]>b[1]:a[0]<b[0];});
        vector<int>d;for(auto&x:e){int y=x[1];int p=lower_bound(d.begin(),d.end(),y)-d.begin();if(p==(int)d.size())d.push_back(y);else d[p]=y;}return d.size();
    }
    int maxEnvelopesDP(vector<vector<int>>& e) {
        sort(e.begin(),e.end(),[](auto&a,auto&b){return a[0]==b[0]?a[1]>b[1]:a[0]<b[0];});
        vector<int>dp(e.size(),1);int ans=0;
        for(int i=0;i<(int)e.size();++i){for(int j=0;j<i;++j)if(e[j][0]<e[i][0]&&e[j][1]<e[i][1])dp[i]=max(dp[i],dp[j]+1);ans=max(ans,dp[i]);}
        return ans;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<vector<vector<int>>>tests={{{5,4},{6,4},{6,7},{2,3}},{{1,1},{1,1},{1,1}},{{4,5},{4,6},{6,7},{2,3},{1,1}}};
    Solution s;cout<<"354 Russian Doll Envelopes\n";
    for(size_t i=0;i<tests.size();++i){int a=s.maxEnvelopesSortDP(tests[i]),b=s.maxEnvelopesDP(tests[i]);cout<<"Case "<<i+1<<" lis="<<a<<" dp="<<b<<" MATCH="<<(a==b?"YES":"NO")<<'\n';}
}