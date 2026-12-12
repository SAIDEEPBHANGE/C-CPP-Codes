#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 vector<vector<string>> solveNQueens(int n){vector<vector<string>>o;vector<string>b(n,string(n,'.'));vector<int>c(n),d1(2*n),d2(2*n);function<void(int)>f=[&](int r){if(r==n){o.push_back(b);return;}for(int x=0;x<n;++x)if(!c[x]&&!d1[r-x+n]&&!d2[r+x]){c[x]=d1[r-x+n]=d2[r+x]=1;b[r][x]='Q';f(r+1);b[r][x]='.';c[x]=d1[r-x+n]=d2[r+x]=0;}};f(0);return o;}
 vector<vector<string>> bitmaskQueens(int n){vector<vector<string>>o;vector<string>b(n,string(n,'.'));function<void(int,int,int,int)>f=[&](int r,int cols,int diag1,int diag2){if(r==n){o.push_back(b);return;}int avail=((1<<n)-1)&~(cols|diag1|diag2);while(avail){int bit=avail&-avail;avail-=bit;int x=__builtin_ctz((unsigned)bit);b[r][x]='Q';f(r+1,cols|bit,((diag1|bit)<<1)&((1<<n)-1),(diag2|bit)>>1);b[r][x]='.';}};f(0,0,0,0);return o;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<int>tests={1,4,5};Solution s;for(int n:tests){auto a=s.solveNQueens(n),b=s.bitmaskQueens(n);cout<<"n="<<n<<" backtracking="<<a.size()<<" bitmask="<<b.size()<<" match="<<(a==b?"yes":"no")<<"\n";}}
