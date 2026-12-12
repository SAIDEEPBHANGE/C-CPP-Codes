#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int calculateStack(string s) {
        stack<pair<int,int>> st; int sign=1,res=0;
        for(int i=0;i<(int)s.size();) {
            if(isdigit((unsigned char)s[i])) {
                int n=0; while(i<(int)s.size()&&isdigit((unsigned char)s[i]))n=n*10+s[i++]-'0';
                res+=sign*n;
            } else if(s[i]=='+') {sign=1;++i;}
            else if(s[i]=='-'){sign=-1;++i;}
            else if(s[i]=='('){st.push({res,sign});res=0;sign=1;++i;}
            else if(s[i]==')'){res*=st.top().second;res+=st.top().first;st.pop();++i;}
            else ++i;
        }
        return res;
    }
    int calculateRec(string s) {
        int i=0;
        function<int()> go=[&]()->int{
            int res=0,sign=1;
            while(i<(int)s.size()) {
                if(isdigit((unsigned char)s[i])) {
                    int n=0;while(i<(int)s.size()&&isdigit((unsigned char)s[i]))n=n*10+s[i++]-'0';
                    res+=sign*n;
                } else if(s[i]=='+'){sign=1;++i;}
                else if(s[i]=='-'){sign=-1;++i;}
                else if(s[i]=='('){++i;res+=sign*go();}
                else if(s[i]==')'){++i;return res;}
                else ++i;
            }
            return res;
        };
        return go();
    }
};
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    vector<string> tests={"1 + 1"," 2-1 + 2","(1+(4+5+2)-3)+(6+8)","-( -2 + 3 )"};
    Solution s; cout<<"224 Basic Calculator\n";
    for(size_t i=0;i<tests.size();++i) {
        int a=s.calculateStack(tests[i]),b=s.calculateRec(tests[i]);
        cout<<"Case "<<i+1<<" stack="<<a<<" recursion="<<b<<" MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}