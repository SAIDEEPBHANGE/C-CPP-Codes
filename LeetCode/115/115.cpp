#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 long long oneDimensional(string s,string t){vector<long long>d(t.size()+1);d[0]=1;for(char c:s)for(int j=(int)t.size()-1;j>=0;--j)if(c==t[j])d[j+1]+=d[j];return d.back();}
 long long twoDimensional(string s,string t){vector<vector<long long>>d(s.size()+1,vector<long long>(t.size()+1));for(int i=0;i<=s.size();++i)d[i][0]=1;for(int i=1;i<=s.size();++i)for(int j=1;j<=t.size();++j){d[i][j]=d[i-1][j];if(s[i-1]==t[j-1])d[i][j]+=d[i-1][j-1];}return d[s.size()][t.size()];}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<pair<string,string>>tests={{"rabbbit","rabbit"},{"babgbag","bag"},{"abc",""},{"abc","d"}};Solution s;for(auto&[a,b]:tests)cout<<a<<" -> "<<b<<" 1D="<<s.oneDimensional(a,b)<<" 2D="<<s.twoDimensional(a,b)<<"\n";}
