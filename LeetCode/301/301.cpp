#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> removeInvalidParenthesesBFS(string s) {
        queue<string> q; q.push(s); unordered_set<string> seen; seen.insert(s);
        vector<string> ans; bool found=false;
        while(!q.empty()) {
            int z=q.size();
            for(int k=0;k<z;++k) {
                string x=q.front();q.pop();
                int bal=0;bool ok=true;
                for(char c:x){if(c=='(')++bal;else if(c==')'){--bal;if(bal<0){ok=false;break;}}}
                if(bal==0&&ok){ans.push_back(x);found=true;}
                if(!found)for(int i=0;i<(int)x.size();++i)if(x[i]=='('||x[i]==')'){
                    string y=x.substr(0,i)+x.substr(i+1);
                    if(seen.insert(y).second)q.push(y);
                }
            }
            if(found)break;
        }
        sort(ans.begin(),ans.end());ans.erase(unique(ans.begin(),ans.end()),ans.end());return ans;
    }
    vector<string> removeInvalidParenthesesDFS(string s) {
        int rmL=0,rmR=0;
        for(char c:s){if(c=='(')++rmL;else if(c==')'){if(rmL)--rmL;else++rmR;}}
        unordered_set<string> out;string cur;
        function<void(int,int,int)> go=[&](int p,int open,int close){
            if(p==(int)s.size()){if(open==0&&close==0)out.insert(cur);return;}
            char c=s[p];
            if(c=='('&&rmL){--rmL;go(p+1,open,close);++rmL;}
            else if(c==')'&&rmR){--rmR;go(p+1,open,close);++rmR;}
            cur.push_back(c);
            if(c!='('&&c!=')')go(p+1,open,close);
            else if(c=='(')go(p+1,open+1,close);
            else if(open>0)go(p+1,open-1,close);
            cur.pop_back();
        };
        go(0,0,0);vector<string>a(out.begin(),out.end());sort(a.begin(),a.end());return a;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<string> tests={"()())()","(a)())()",")(","","((j"};
    Solution s;cout<<"301 Remove Invalid Parentheses\n";
    for(size_t i=0;i<tests.size();++i){
        auto a=s.removeInvalidParenthesesBFS(tests[i]),b=s.removeInvalidParenthesesDFS(tests[i]);
        cout<<"Case "<<i+1<<" bfs="<<a.size()<<" dfs="<<b.size()<<" MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}