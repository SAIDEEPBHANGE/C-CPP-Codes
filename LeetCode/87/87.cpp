#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 bool memoized(string a,string b){int n=a.size();if(n!=(int)b.size())return false;vector<vector<vector<int>>>m(n,vector<vector<int>>(n,vector<int>(n+1,-1)));function<bool(int,int,int)>f=[&](int i,int j,int len){if(a.substr(i,len)==b.substr(j,len))return true;string x=a.substr(i,len),y=b.substr(j,len);string sx=x,sy=y;sort(sx.begin(),sx.end());sort(sy.begin(),sy.end());if(sx!=sy)return false;int&v=m[i][j][len];if(v!=-1)return(bool)v;for(int k=1;k<len;++k)if((f(i,j,k)&&f(i+k,j+k,len-k))||(f(i,j+len-k,k)&&f(i+k,j,len-k))){v=1;return true;}v=0;return false;};return n==0?true:f(0,0,n);}
 bool bottomUp(string a,string b){int n=a.size();if(n!=(int)b.size())return false;if(!n)return true;vector<vector<vector<char>>>d(n,vector<vector<char>>(n,vector<char>(n+1)));for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j][1]=a[i]==b[j];for(int len=2;len<=n;++len)for(int i=0;i+len<=n;++i)for(int j=0;j+len<=n;++j){string x=a.substr(i,len),y=b.substr(j,len);sort(x.begin(),x.end());sort(y.begin(),y.end());if(x!=y)continue;for(int k=1;k<len&&!d[i][j][len];++k)d[i][j][len]= (d[i][j][k]&&d[i+k][j+k][len-k])||(d[i][j+len-k][k]&&d[i+k][j][len-k]);}return d[0][0][n];}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<pair<string,string>>tests={{"great","rgeat"},{"abcde","caebd"},{"a","a"},{"abc","bca"}};Solution s;for(auto&[a,b]:tests)cout<<a<<" / "<<b<<" memo="<<s.memoized(a,b)<<" bottom-up="<<s.bottomUp(a,b)<<"\n";}
