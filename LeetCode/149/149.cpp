#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 int slopeHash(vector<vector<int>>&p){int n=p.size(),best=0;for(int i=0;i<n;++i){unordered_map<string,int>cnt;int dup=0,local=0;for(int j=i+1;j<n;++j){long long dx=(long long)p[j][0]-p[i][0],dy=(long long)p[j][1]-p[i][1];if(dx==0&&dy==0){++dup;continue;}long long g=gcd(llabs(dx),llabs(dy));dx/=g;dy/=g;if(dx<0||(dx==0&&dy<0))dx=-dx,dy=-dy;string k=to_string(dx)+","+to_string(dy);local=max(local,++cnt[k]);}best=max(best,local+dup+1);}return best;}
 int canonicalLines(vector<vector<int>>&p){int n=p.size(),best=0;if(n<=2)return n;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){long long A=(long long)p[j][1]-p[i][1],B=(long long)p[i][0]-p[j][0];if(A==0&&B==0)continue;long long C=-(A*p[i][0]+B*p[i][1]);long long g=gcd(gcd(llabs(A),llabs(B)),llabs(C));A/=g;B/=g;C/=g;if(A<0||(A==0&&B<0))A=-A,B=-B,C=-C;int count=0;for(auto&q:p)if(A*q[0]+B*q[1]+C==0)++count;best=max(best,count);}return best?best:n;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<vector<vector<int>>>tests={{{1,1},{2,2},{3,3}},{{1,1},{3,2},{5,3},{4,1},{2,3},{1,4}},{{0,0},{0,0},{1,1}}};Solution s;for(auto p:tests)cout<<"slope-hash="<<s.slopeHash(p)<<" canonical-lines="<<s.canonicalLines(p)<<"\n";}
