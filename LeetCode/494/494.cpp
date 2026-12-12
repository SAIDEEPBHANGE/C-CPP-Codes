#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findTargetSumWays(vector<int>& nums,int target) {
        int sum=accumulate(nums.begin(),nums.end(),0);
        if((target+sum)&1||target>sum||target<-sum)return 0;
        int need=(target+sum)/2;
        vector<int> dp(need+1);dp[0]=1;
        for(int x:nums)for(int j=need;j>=x;--j)dp[j]+=dp[j-x];
        return dp[need];
    }
    int findTargetSumWaysMemo(vector<int>& nums,int target) {
        unordered_map<string,int> memo;
        function<int(int,int)> dfs=[&](int i,int total){
            if(i==(int)nums.size())return total==target?1:0;
            string key=to_string(i)+","+to_string(total);
            if(memo.count(key))return memo[key];
            return memo[key]=dfs(i+1,total+nums[i])+dfs(i+1,total-nums[i]);
        };
        return dfs(0,0);
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s;
    vector<tuple<vector<int>,int>> tests={
        {{1,1,1,1,1},3},{{1},1},{{1},2},{{0,0,0,1},1},{{1,2,1},0}
    };
    cout<<"Problem 494 - Target Sum\n";
    for(int i=0;i<(int)tests.size();++i){
        auto [nums,target]=tests[i];
        int a=s.findTargetSumWays(nums,target),b=s.findTargetSumWaysMemo(nums,target);
        cout<<"Case "<<i+1<<": dp="<<a<<", memoDFS="<<b<<" match="<<(a==b?"yes":"NO")<<'\n';
    }
}