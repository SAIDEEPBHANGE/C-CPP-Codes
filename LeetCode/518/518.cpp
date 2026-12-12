#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int change(int amount,vector<int>& coins) {
        vector<int> dp(amount+1);dp[0]=1;
        for(int coin:coins)for(int j=coin;j<=amount;++j)dp[j]+=dp[j-coin];
        return dp[amount];
    }
    int changeTable(int amount,vector<int>& coins) {
        vector<vector<int>> dp(coins.size()+1,vector<int>(amount+1));
        dp[0][0]=1;
        for(int i=1;i<= (int)coins.size();++i)
            for(int j=0;j<=amount;++j){
                dp[i][j]=dp[i-1][j];
                if(j>=coins[i-1])dp[i][j]+=dp[i][j-coins[i-1]];
            }
        return dp[coins.size()][amount];
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s;
    vector<pair<int,vector<int>>> tests={{5,{1,2,5}},{3,{2}},{10,{10}},{0,{1,2}}, {4,{1,3,4}}};
    cout<<"Problem 518 - Coin Change II\n";
    for(int i=0;i<(int)tests.size();++i){
        int a=s.change(tests[i].first,tests[i].second),b=s.changeTable(tests[i].first,tests[i].second);
        cout<<"Case "<<i+1<<": rolling="<<a<<", 2D="<<b<<" match="<<(a==b?"yes":"NO")<<'\n';
    }
}