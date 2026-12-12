#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 vector<int> slidingWindow(string s,vector<string>&w){vector<int>o;if(w.empty()||w[0].empty())return o;int z=w[0].size(),n=w.size();unordered_map<string,int>need;for(auto&x:w)++need[x];for(int off=0;off<z;++off){int l=off,c=0;unordered_map<string,int>have;for(int r=off;r+z<=s.size();r+=z){string x=s.substr(r,z);if(!need.count(x)){have.clear();c=0;l=r+z;continue;}if(++have[x]<=need[x])++c;while(have[x]>need[x]){string y=s.substr(l,z);--have[y];if(have[y]<need[y])--c;l+=z;}if(c==n){o.push_back(l);string y=s.substr(l,z);--have[y];--c;l+=z;}}}sort(o.begin(),o.end());return o;}
 vector<int> bruteForce(string s,vector<string>&w){vector<int>o;if(w.empty()||w[0].empty())return o;int len=w.size()*w[0].size();unordered_map<string,int>need;for(auto&x:w)++need[x];for(int i=0;i+len<=s.size();++i){auto h=need;bool ok=1;for(int j=i;j<i+len;j+=w[0].size()){auto it=h.find(s.substr(j,w[0].size()));if(it==h.end()||--it->second<0){ok=0;break;}}if(ok)o.push_back(i);}return o;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<pair<string,vector<string>>>tests={{"barfoothefoobarman",{"foo","bar"}},{"wordgoodgoodgoodbestword",{"word","good","best","good"}},{"aaaaaa",{"aa","aa"}}};Solution s;for(auto&[x,w]:tests){auto a=s.slidingWindow(x,w),b=s.bruteForce(x,w);cout<<x<<" window=";for(int i:a)cout<<i<<' ';cout<<" brute=";for(int i:b)cout<<i<<' ';cout<<" match="<<(a==b?"yes":"no")<<"\n";}}
