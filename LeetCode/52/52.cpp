#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 int backtracking(int n){int ans=0;vector<int>c(n),d1(2*n),d2(2*n);function<void(int)>f=[&](int r){if(r==n){++ans;return;}for(int x=0;x<n;++x)if(!c[x]&&!d1[r-x+n]&&!d2[r+x]){c[x]=d1[r-x+n]=d2[r+x]=1;f(r+1);c[x]=d1[r-x+n]=d2[r+x]=0;}};f(0);return ans;}
 int bitmaskSearch(int n){int ans=0,mask=(1<<n)-1;function<void(int,int,int,int)>f=[&](int r,int c,int a,int b){if(r==n){++ans;return;}int avail=mask&~(c|a|b);while(avail){int bit=avail&-avail;avail-=bit;f(r+1,c|bit,((a|bit)<<1)&mask,(b|bit)>>1);}};f(0,0,0,0);return ans;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<int>tests={1,4,8};Solution s;for(int n:tests)cout<<"n="<<n<<" row-backtracking="<<s.backtracking(n)<<" bitmask="<<s.bitmaskSearch(n)<<"\n";}
