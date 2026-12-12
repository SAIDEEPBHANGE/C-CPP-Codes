#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfitCooldownDP(vector<int>& p) {
        int n=p.size();if(!n)return 0;
        vector<int> buy(n),sell(n),rest(n);
        buy[0]=-p[0];sell[0]=0;rest[0]=0;
        for(int i=1;i<n;++i){
            buy[i]=max(buy[i-1],rest[i-1]-p[i]);
            sell[i]=buy[i-1]+p[i];
            rest[i]=max(rest[i-1],sell[i-1]);
        }
        return max(sell[n-1],rest[n-1]);
    }
    int maxProfitCooldownState(vector<int>& p) {
        int buy=INT_MIN/2,sell=0,rest=0;
        for(int x:p){int nb=max(buy,rest-x),ns=buy+x,nr=max(rest,sell);buy=nb;sell=ns;rest=nr;}
        return max(sell,rest);
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<vector<int>> tests={{1,2,3,0,2},{},{1},{1,2,4}};
    Solution s;cout<<"309 Best Time to Buy and Sell Stock with Cooldown\n";
    for(size_t i=0;i<tests.size();++i){
        int a=s.maxProfitCooldownDP(tests[i]),b=s.maxProfitCooldownState(tests[i]);
        cout<<"Case "<<i+1<<" dp="<<a<<" state="<<b<<" MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}