#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfitIV2D(int k, vector<int>& p) {
        int n=p.size();
        if (k>=n/2) { int ans=0; for(int i=1;i<n;++i) ans+=max(0,p[i]-p[i-1]); return ans; }
        vector<vector<int>> dp(k+1,vector<int>(2,INT_MIN/4));
        for(int t=0;t<=k;++t) dp[t][0]=0;
        for(int x:p) for(int t=k;t>=1;--t) {
            dp[t][1]=max(dp[t][1],dp[t][0]-x);
            dp[t][0]=max(dp[t][0],dp[t][1]+x);
        }
        int ans=0; for(int t=0;t<=k;++t) ans=max(ans,dp[t][0]);
        return ans;
    }
    int maxProfitIV1D(int k, vector<int>& p) {
        int n=p.size();
        if(k==0||n==0) return 0;
        if(k>=n/2) { int ans=0; for(int i=1;i<n;++i) ans+=max(0,p[i]-p[i-1]); return ans; }
        vector<int> buy(k+1,INT_MIN/2), sell(k+1,0);
        for(int x:p) for(int t=1;t<=k;++t) {
            buy[t]=max(buy[t],sell[t-1]-x);
            sell[t]=max(sell[t],buy[t]+x);
        }
        return sell[k];
    }
};
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    vector<pair<int,vector<int>>> tests={{2,{2,4,1}}, {2,{3,2,6,5,0,3}}, {4,{1,2,3,4,5}}, {0,{1,2,3}}};
    Solution s;
    cout << "188 Best Time to Buy and Sell Stock IV\n";
    for(size_t i=0;i<tests.size();++i) {
        int a=s.maxProfitIV2D(tests[i].first,tests[i].second);
        int b=s.maxProfitIV1D(tests[i].first,tests[i].second);
        cout << "Case " << i+1 << " 2d=" << a << " 1d=" << b
             << " MATCH=" << (a==b?"YES":"NO") << '\n';
    }
}