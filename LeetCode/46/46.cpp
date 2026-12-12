#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 vector<vector<int>> backtracking(vector<int>a){vector<vector<int>>o;vector<int>c;vector<char>u(a.size());function<void()>f=[&](){if(c.size()==a.size()){o.push_back(c);return;}for(int i=0;i<a.size();++i)if(!u[i]){u[i]=1;c.push_back(a[i]);f();c.pop_back();u[i]=0;}};f();return o;}
 vector<vector<int>> nextPermutation(vector<int>a){sort(a.begin(),a.end());vector<vector<int>>o;do{o.push_back(a);}while(next_permutation(a.begin(),a.end()));return o;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<vector<int>>tests={{1,2,3},{0,1},{5}};Solution s;for(auto a:tests){auto x=s.backtracking(a),y=s.nextPermutation(a);sort(x.begin(),x.end());sort(y.begin(),y.end());cout<<"input=";for(int v:a)cout<<v<<' ';cout<<" backtracking="<<x.size()<<" next_permutation="<<y.size()<<" match="<<(x==y?"yes":"no")<<"\n";}}
