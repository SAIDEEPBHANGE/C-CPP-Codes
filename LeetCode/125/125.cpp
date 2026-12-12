#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 bool twoPointers(string s){int l=0,r=s.size()-1;while(l<r){while(l<r&&!isalnum((unsigned char)s[l]))++l;while(l<r&&!isalnum((unsigned char)s[r]))--r;if(tolower((unsigned char)s[l])!=tolower((unsigned char)s[r]))return false;++l;--r;}return true;}
 bool normalized(string s){string t;for(unsigned char c:s)if(isalnum(c))t+=tolower(c);string r=t;reverse(r.begin(),r.end());return t==r;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<string>tests={"A man, a plan, a canal: Panama","race a car"," ","0P"};Solution s;for(auto x:tests)cout<<'"'<<x<<"" two-pointer="<<s.twoPointers(x)<<" normalized="<<s.normalized(x)<<"\n";}
