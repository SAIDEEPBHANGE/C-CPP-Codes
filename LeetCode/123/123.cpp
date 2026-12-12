#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 int stateDP(vector<int>&p){int buy1=INT_MIN/2,sell1=0,buy2=INT_MIN/2,sell2=0;for(int x:p){buy1=max(buy1,-x);sell1=max(sell1,buy1+x);buy2=max(buy2,sell1-x);sell2=max(sell2,buy2+x);}return sell2;}
 int splitDP(vector<int>&p){int n=p.size();if(!n)return 0;vector<int>left(n),right(n);int low=p[0];for(int i=1;i<n;++i){left[i]=max(left[i-1],p[i]-low);low=min(low,p[i]);}int high=p[n-1];for(int i=n-2;i>=0;--i){right[i]=max(right[i+1],high-p[i]);high=max(high,p[i]);}int ans=0;for(int i=0;i<n;++i)ans=max(ans,left[i]+right[i]);return ans;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<vector<int>>tests={{3,3,5,0,0,3,1,4},{1,2,3,4,5},{7,6,4,3,1},{}};Solution s;for(auto p:tests)cout<<"prices="<<p.size()<<" state-DP="<<s.stateDP(p)<<" split-DP="<<s.splitDP(p)<<"\n";}
