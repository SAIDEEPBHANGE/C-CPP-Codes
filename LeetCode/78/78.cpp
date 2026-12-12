#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 vector<vector<int>> bitmask(vector<int>&a){vector<vector<int>>o;for(int m=0;m<(1<<(int)a.size());++m){vector<int>x;for(int i=0;i<a.size();++i)if(m>>i&1)x.push_back(a[i]);o.push_back(x);}return o;}
 vector<vector<int>> backtracking(vector<int>&a){vector<vector<int>>o;vector<int>cur;function<void(int)>f=[&](int i){if(i==a.size()){o.push_back(cur);return;}f(i+1);cur.push_back(a[i]);f(i+1);cur.pop_back();};f(0);return o;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<vector<int>>tests={{1,2,3},{0},{}};Solution s;for(auto a:tests){auto x=s.bitmask(a),y=s.backtracking(a);sort(x.begin(),x.end());sort(y.begin(),y.end());cout<<"input-size="<<a.size()<<" bitmask="<<x.size()<<" recursion="<<y.size()<<" match="<<(x==y?"yes":"no")<<"\n";}}
