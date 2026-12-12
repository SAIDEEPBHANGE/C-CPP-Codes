#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        if(intervals.empty()) return 0;
        sort(intervals.begin(),intervals.end(),[](auto&a,auto&b){return a[1]<b[1];});
        int end=intervals[0][1],keep=1;
        for(int i=1;i<(int)intervals.size();++i)if(intervals[i][0]>=end)end=intervals[i][1],++keep;
        return (int)intervals.size()-keep;
    }
    int eraseOverlapIntervalsDP(vector<vector<int>>& intervals) {
        if(intervals.empty()) return 0;
        sort(intervals.begin(),intervals.end());
        int n=intervals.size();
        vector<int> dp(n,1);
        for(int i=0;i<n;++i)for(int j=0;j<i;++j)
            if(intervals[j][1]<=intervals[i][0])dp[i]=max(dp[i],dp[j]+1);
        int keep=*max_element(dp.begin(),dp.end());
        return n-keep;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s;
    vector<vector<vector<int>>> tests={
        {{1,2},{2,3},{3,4},{1,3}},
        {{1,2},{1,2},{1,2}},
        {{1,100},{11,22},{1,11},{2,12}},
        {{},{}}
    };
    cout<<"Problem 435 - Non-overlapping Intervals\n";
    for(int i=0;i<(int)tests.size();++i){
        vector<vector<int>> a=tests[i], b=tests[i];
        if(i==3) a.clear(),b.clear();
        int x=s.eraseOverlapIntervals(a),y=s.eraseOverlapIntervalsDP(b);
        cout<<"Case "<<i+1<<": greedy="<<x<<", dp="<<y<<" match="<<(x==y?"yes":"NO")<<'\n';
    }
}