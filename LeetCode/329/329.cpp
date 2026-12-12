#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestIncreasingPathDFS(vector<vector<int>>& m) {
        int r=m.size(),c=r?m[0].size():0;if(!r||!c)return 0;
        vector<vector<int>> dp(r,vector<int>(c));
        int di[]={-1,1,0,0},dj[]={0,0,-1,1};
        function<int(int,int)> go=[&](int i,int j){
            if(dp[i][j])return dp[i][j];dp[i][j]=1;
            for(int k=0;k<4;++k){int ni=i+di[k],nj=j+dj[k];if(ni>=0&&nj>=0&&ni<r&&nj<c&&m[ni][nj]>m[i][j])dp[i][j]=max(dp[i][j],1+go(ni,nj));}
            return dp[i][j];
        };
        int ans=0;for(int i=0;i<r;++i)for(int j=0;j<c;++j)ans=max(ans,go(i,j));
        return ans;
    }
    int longestIncreasingPathTopo(vector<vector<int>>& m) {
        int r=m.size(),c=r?m[0].size():0;if(!r||!c)return 0;
        vector<vector<int>> indeg(r,vector<int>(c));int di[]={-1,1,0,0},dj[]={0,0,-1,1};
        for(int i=0;i<r;++i)for(int j=0;j<c;++j)for(int k=0;k<4;++k){int ni=i+di[k],nj=j+dj[k];if(ni>=0&&nj>=0&&ni<r&&nj<c&&m[ni][nj]>m[i][j])++indeg[i][j];}
        queue<pair<int,int>>q;for(int i=0;i<r;++i)for(int j=0;j<c;++j)if(indeg[i][j]==0)q.push({i,j});
        int ans=0;
        while(!q.empty()){++ans;int z=q.size();while(z--){
            auto [i,j]=q.front();q.pop();
            for(int k=0;k<4;++k){int ni=i+di[k],nj=j+dj[k];if(ni>=0&&nj>=0&&ni<r&&nj<c&&m[ni][nj]<m[i][j]&&--indeg[ni][nj]==0)q.push({ni,nj});}
        }}
        return ans;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<vector<vector<int>>> tests={{{9,9,4},{6,6,8},{2,1,1}},{{3,4,5},{3,2,6},{2,2,1}},{{7}}};
    Solution s;cout<<"329 Longest Increasing Path in a Matrix\n";
    for(size_t i=0;i<tests.size();++i){int a=s.longestIncreasingPathDFS(tests[i]),b=s.longestIncreasingPathTopo(tests[i]);cout<<"Case "<<i+1<<" dfs="<<a<<" topo="<<b<<" MATCH="<<(a==b?"YES":"NO")<<'\n';}
}