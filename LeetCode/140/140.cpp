#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 vector<string> memoized(string s,vector<string>&words){unordered_set<string>d(words.begin(),words.end());unordered_map<int,vector<string>>memo;function<vector<string>(int)>f=[&](int i){if(memo.count(i))return memo[i];vector<string>o;if(i==(int)s.size()){o.push_back("");return memo[i]=o;}for(int j=i+1;j<=s.size();++j){string w=s.substr(i,j-i);if(d.count(w))for(auto tail:f(j))o.push_back(w+(tail.empty()?"":" "+tail));}return memo[i]=o;};return f(0);}
 vector<string> bottomUp(string s,vector<string>&words){unordered_set<string>d(words.begin(),words.end());vector<vector<string>>dp(s.size()+1);dp[s.size()].push_back("");for(int i=(int)s.size()-1;i>=0;--i)for(int j=i+1;j<=s.size();++j){string w=s.substr(i,j-i);if(d.count(w))for(auto&tail:dp[j])dp[i].push_back(w+(tail.empty()?"":" "+tail));}return dp[0];}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<pair<string,vector<string>>>tests={{"catsanddog",{"cat","cats","and","sand","dog"}},{"pineapplepenapple",{"apple","pen","applepen","pine","pineapple"}},{"catsandog",{"cats","dog","sand","and","cat"}}};Solution s;for(auto&[x,w]:tests){auto a=s.memoized(x,w),b=s.bottomUp(x,w);sort(a.begin(),a.end());sort(b.begin(),b.end());cout<<x<<" memo=";for(auto&v:a)cout<<'['<<v<<"] ";cout<<" bottom-up=";for(auto&v:b)cout<<'['<<v<<"] ";cout<<" match="<<(a==b?"yes":"no")<<"\n";}}
