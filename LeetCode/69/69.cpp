#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 int binarySearch(int x){long long l=0,r=x;while(l<=r){long long m=(l+r)/2;if(m*m<=x)l=m+1;else r=m-1;}return (int)r;}
 int newton(int x){if(x<2)return x;long long r=x;while(r*r>x)r=(r+x/r)/2;return (int)r;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<int>tests={0,1,4,8,2147395599};Solution s;for(int x:tests)cout<<x<<" binary="<<s.binarySearch(x)<<" Newton="<<s.newton(x)<<"\n";}
