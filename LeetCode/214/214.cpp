#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string shortestPalindromePrefix(string s) {
        int n=s.size();
        for(int k=n;k>=0;--k) {
            string p=s.substr(0,k),r=p; reverse(r.begin(),r.end());
            if(p==r) { string add=s.substr(k); reverse(add.begin(),add.end()); return add+s; }
        }
        return s;
    }
    string shortestPalindromeKMP(string s) {
        string r=s; reverse(r.begin(),r.end());
        string t=s+'#'+r; vector<int> pi(t.size());
        for(int i=1;i<(int)t.size();++i) {
            int j=pi[i-1]; while(j&&t[i]!=t[j])j=pi[j-1];
            if(t[i]==t[j])++j; pi[i]=j;
        }
        string add=s.substr(pi.back()); reverse(add.begin(),add.end()); return add+s;
    }
};
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    vector<string> tests={"aacecaaa","abcd","","abbacd","race"};
    Solution s; cout<<"214 Shortest Palindrome\n";
    for(size_t i=0;i<tests.size();++i) {
        string a=s.shortestPalindromePrefix(tests[i]),b=s.shortestPalindromeKMP(tests[i]);
        cout<<"Case "<<i+1<<" prefix="<<a<<" kmp="<<b<<" MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}