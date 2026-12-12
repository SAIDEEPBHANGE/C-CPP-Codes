#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string decodeString(string s) {
        function<string(int&)> parse = [&](int &i) {
            string res;
            while (i < (int)s.size() && s[i] != ']') {
                if (isalpha((unsigned char)s[i])) res += s[i++];
                else {
                    int k=0;
                    while (i<(int)s.size() && isdigit((unsigned char)s[i])) k=k*10+s[i++]-'0';
                    ++i;
                    string t=parse(i);
                    ++i;
                    while(k--) res += t;
                }
            }
            return res;
        };
        int i=0;
        return parse(i);
    }
    string decodeStringStack(string s) {
        vector<int> nums;
        vector<string> strs(1);
        int i=0;
        while(i<(int)s.size()) {
            if(isdigit((unsigned char)s[i])) {
                int k=0;
                while(isdigit((unsigned char)s[i])) k=k*10+s[i++]-'0';
                nums.push_back(k);
            } else if(s[i]=='[') {
                ++i;
                strs.push_back("");
            } else if(s[i]==']') {
                int k=nums.back(); nums.pop_back();
                string t=strs.back(); strs.pop_back();
                while(k--) strs.back() += t;
                ++i;
            } else strs.back() += s[i++];
        }
        return strs[0];
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    Solution s;
    vector<string> tests={"3[a]2[bc]","3[a2[c]]","2[abc]3[cd]ef","abc","10[a]"};
    cout<<"Problem 394 - Decode String\n";
    for(int i=0;i<(int)tests.size();++i) {
        string a=s.decodeString(tests[i]), b=s.decodeStringStack(tests[i]);
        cout<<"Case "<<i+1<<" recursive="<<a<<" stack="<<b
            <<" match="<<(a==b?"yes":"NO")<<'\n';
    }
}