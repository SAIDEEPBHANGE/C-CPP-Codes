#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int calculateMinimumHPBottomUp(vector<vector<int>>& d) {
        int n = d.size(), m = d[0].size();
        vector<vector<int>> dp(n, vector<int>(m));
        dp[n-1][m-1] = max(1, 1-d[n-1][m-1]);
        for (int i=n-1;i>=0;--i) for (int j=m-1;j>=0;--j) {
            if (i==n-1 && j==m-1) continue;
            int need = INT_MAX;
            if (i+1<n) need = min(need, dp[i+1][j]);
            if (j+1<m) need = min(need, dp[i][j+1]);
            dp[i][j] = max(1, need-d[i][j]);
        }
        return dp[0][0];
    }
    int calculateMinimumHPMemo(vector<vector<int>>& d) {
        int n=d.size(), m=d[0].size();
        vector<vector<int>> dp(n, vector<int>(m,-1));
        function<int(int,int)> go = [&](int i,int j)->int {
            if (i>=n || j>=m) return INT_MAX;
            if (dp[i][j]!=-1) return dp[i][j];
            if (i==n-1 && j==m-1) return dp[i][j]=max(1,1-d[i][j]);
            return dp[i][j]=max(1,min(go(i+1,j),go(i,j+1))-d[i][j]);
        };
        return go(0,0);
    }
};
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    vector<vector<vector<int>>> tests = {
        {{-2,-3,3},{-5,-10,1},{10,30,-5}},
        {{0}},
        {{1,-3,3},{0,-2,0},{-3,-3,-3}}
    };
    Solution s;
    cout << "174 Dungeon Game\n";
    for (size_t i=0;i<tests.size();++i) {
        int a=s.calculateMinimumHPBottomUp(tests[i]), b=s.calculateMinimumHPMemo(tests[i]);
        cout << "Case " << i+1 << " bottom_up=" << a << " memo=" << b
             << " MATCH=" << (a==b?"YES":"NO") << '\n';
    }
}