#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<double> medianSlidingWindow(vector<int>& nums,int k) {
        if(k==0)return {};
        multiset<long long> left,right;
        vector<double> ans;
        auto rebalance=[&](){
            while(left.size()>right.size()+1){auto it=prev(left.end());right.insert(*it);left.erase(it);}
            while(right.size()>left.size()){left.insert(*right.begin());right.erase(right.begin());}
        };
        for(int i=0;i<(int)nums.size();++i){
            long long x=nums[i]; left.insert(x);rebalance();
            if(i>=k){long long y=nums[i-k];auto it=left.find(y);if(it!=left.end())left.erase(it);else right.erase(right.find(y));rebalance();}
            if(i>=k-1){
                if(k%2)ans.push_back(*prev(left.end()));
                else ans.push_back((*prev(left.end())+*right.begin())/2.0);
            }
        }
        return ans;
    }
    vector<double> medianSlidingWindowSort(vector<int>& nums,int k) {
        vector<double> ans;
        if(k<=0||k>(int)nums.size())return ans;
        for(int i=0;i+k<= (int)nums.size();++i){
            vector<long long>w(nums.begin()+i,nums.begin()+i+k);sort(w.begin(),w.end());
            if(k%2)ans.push_back(w[k/2]);else ans.push_back((w[k/2-1]+w[k/2])/2.0);
        }
        return ans;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s;
    vector<pair<vector<int>,int>> tests={
        {{1,3,-1,-3,5,3,6,7},3},
        {{1,2,3,4,2,3,1,4,0},4},
        {{2147483647,-2147483648,0},2},
        {{5,2,2,7},1}
    };
    cout<<"Problem 480 - Sliding Window Median\n";
    for(int i=0;i<(int)tests.size();++i){
        auto a=s.medianSlidingWindow(tests[i].first,tests[i].second);
        auto b=s.medianSlidingWindowSort(tests[i].first,tests[i].second);
        cout<<"Case "<<i+1<<": ";
        for(double x:a)cout<<fixed<<setprecision(1)<<x<<" ";
        cout<<"| ";
        for(double x:b)cout<<fixed<<setprecision(1)<<x<<" ";
        cout<<"match="<<(a==b?"yes":"NO")<<'\n';
    }
}