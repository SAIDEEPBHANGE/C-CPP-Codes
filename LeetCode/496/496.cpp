#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1,vector<int>& nums2) {
        unordered_map<int,int> pos;
        for(int i=0;i<(int)nums2.size();++i)pos[nums2[i]]=i;
        vector<int> ans;
        for(int x:nums1){
            int v=-1;
            for(int i=pos[x]+1;i<(int)nums2.size();++i)if(nums2[i]>x){v=nums2[i];break;}
            ans.push_back(v);
        }
        return ans;
    }
    vector<int> nextGreaterElementMonotonic(vector<int>& nums1,vector<int>& nums2) {
        unordered_map<int,int> next;
        stack<int> st;
        for(int x:nums2){
            while(!st.empty()&&st.top()<x){next[st.top()]=x;st.pop();}
            st.push(x);
        }
        for(int x:nums2)if(!next.count(x))next[x]=-1;
        vector<int> ans;
        for(int x:nums1)ans.push_back(next[x]);
        return ans;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s;
    vector<pair<vector<int>,vector<int>>> tests={
        {{4,1,2},{1,3,4,2}},
        {{2,4},{1,2,3,4}},
        {{1,3,5,2,4},{6,5,4,3,2,1,7}},
        {{},{1,2,3}}
    };
    cout<<"Problem 496 - Next Greater Element I\n";
    for(int i=0;i<(int)tests.size();++i){
        auto a=s.nextGreaterElement(tests[i].first,tests[i].second);
        auto b=s.nextGreaterElementMonotonic(tests[i].first,tests[i].second);
        cout<<"Case "<<i+1<<": ";
        for(int x:a)cout<<x<<" ";
        cout<<"| ";
        for(int x:b)cout<<x<<" ";
        cout<<"match="<<(a==b?"yes":"NO")<<'\n';
    }
}