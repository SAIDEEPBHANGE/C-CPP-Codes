#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 bool greedy(string s,string p){int i=0,j=0,st=-1,mark=-1;while(i<s.size()){if(j<p.size()&&(p[j]=='?'||p[j]==s[i]))++i,++j;else if(j<p.size()&&p[j]=='*')st=j++,mark=i;else if(st!=-1)j=st+1,i=++mark;else return false;}while(j<p.size()&&p[j]=='*')++j;return j==p.size();}
 bool dynamicProgramming(string s,string p){vector<char>d(p.size()+1),n(p.size()+1);d[0]=1;for(int j=1;j<=p.size();++j)d[j]=d[j-1]&&p[j-1]=='*';for(char c:s){fill(n.begin(),n.end(),0);for(int j=1;j<=p.size();++j)n[j]=p[j-1]=='*'?(n[j-1]||d[j]):(d[j-1]&&(p[j-1]=='?'||p[j-1]==c));d.swap(n);}return d.back();}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<pair<string,string>>tests={{"aa","a"},{"aa","*"},{"cb","?a"},{"adceb","*a*b"},{"","***"}};Solution s;for(auto&[a,b]:tests)cout<<a<<" / "<<b<<" greedy="<<s.greedy(a,b)<<" dp="<<s.dynamicProgramming(a,b)<<"\n";}
