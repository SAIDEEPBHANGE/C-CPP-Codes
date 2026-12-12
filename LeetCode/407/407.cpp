#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        int m=heightMap.size(), n=heightMap[0].size();
        if(m<3||n<3) return 0;
        priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;
        vector<vector<bool>> vis(m,vector<bool>(n,false));
        for(int i=0;i<m;++i) for(int j=0;j<n;++j)
            if(i==0||j==0||i==m-1||j==n-1) {
                pq.emplace(heightMap[i][j],i,j); vis[i][j]=true;
            }
        int ans=0;
        int dirs[4][2]={1,0,-1,0,0,1,0,-1};
        while(!pq.empty()) {
            auto [h,r,c]=pq.top(); pq.pop();
            for(auto &d:dirs) {
                int x=r+d[0], y=c+d[1];
                if(x<0||y<0||x>=m||y>=n||vis[x][y]) continue;
                vis[x][y]=true;
                if(heightMap[x][y]<h) ans+=h-heightMap[x][y];
                pq.emplace(max(h,heightMap[x][y]),x,y);
            }
        }
        return ans;
    }
    int trapRainWaterLevels(vector<vector<int>>& a) {
        int m=a.size(),n=a[0].size();
        if(m<3||n<3)return 0;
        int lo=INT_MAX,hi=INT_MIN;
        for(auto &row:a)for(int h:row){lo=min(lo,h);hi=max(hi,h);}
        int ans=0;
        for(int level=lo+1;level<=hi;++level) {
            queue<pair<int,int>> q;
            vector<vector<bool>> outside(m,vector<bool>(n,false));
            for(int i=0;i<m;++i)for(int j=0;j<n;++j)
                if(i==0||j==0||i==m-1||j==n-1&&a[i][j]<level) {
                    if(a[i][j]<level&&!outside[i][j])q.push({i,j}),outside[i][j]=true;
                }
            int dirs[4][2]={1,0,-1,0,0,1,0,-1};
            while(!q.empty()){
                auto [r,c]=q.front();q.pop();
                for(auto &d:dirs){int x=r+d[0],y=c+d[1];if(x>=0&&y>=0&&x<m&&y<n&&a[x][y]<level&&!outside[x][y])outside[x][y]=true,q.push({x,y});}
            }
            for(int i=1;i<m-1;++i)for(int j=1;j<n-1;++j)
                if(a[i][j]<level&&!outside[i][j])++ans;
        }
        return ans;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s;
    vector<vector<vector<int>>> tests={
        {{1,4,3,1,3,2},{3,2,1,3,2,4},{2,3,3,2,3,1}},
        {{12,13,1,12},{13,4,13,12},{13,8,10,12},{12,13,12,12},{13,13,13,13}},
        {{1,1,1},{1,0,1},{1,1,1}}
    };
    cout<<"Problem 407 - Trapping Rain Water II\n";
    for(int i=0;i<(int)tests.size();++i){
        int a=s.trapRainWater(tests[i]),b=s.trapRainWaterLevels(tests[i]);
        cout<<"Case "<<i+1<<": heap="<<a<<", levelBFS="<<b<<" match="<<(a==b?"yes":"NO")<<'\n';
    }
}