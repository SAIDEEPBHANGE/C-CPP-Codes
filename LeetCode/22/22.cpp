#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 vector<string> backtracking(int n){vector<string>o;string s;function<void(int,int)>f=[&](int a,int b){if(s.size()==2*n){o.push_back(s);return;}if(a<n){s+='(';f(a+1,b);s.pop_back();}if(b<a){s+=')';f(a,b+1);s.pop_back();}};f(0,0);return o;}
 vector<string> iterative(int n){vector<string>o;queue<tuple<string,int,int>>q;q.push({"",0,0});while(!q.empty()){auto [s,a,b]=q.front();q.pop();if(s.size()==2*n){o.push_back(s);continue;}if(a<n)q.push({s+'(',a+1,b});if(b<a)q.push({s+')',a,b+1});}return o;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<int>tests={0,1,3,4};Solution s;for(int n:tests){auto a=s.backtracking(n),b=s.iterative(n);sort(a.begin(),a.end());sort(b.begin(),b.end());cout<<"n="<<n<<" backtracking="<<a.size()<<" iterative="<<b.size()<<" match="<<(a==b?"yes":"no")<<"\n";for(auto&x:a)cout<<x<<' ';cout<<"\n";}}
