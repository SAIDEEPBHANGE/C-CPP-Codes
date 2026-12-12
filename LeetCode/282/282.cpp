#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> addOperatorsDFS(string num,int target) {
        vector<string> ans;
        function<void(int,long,long,string)> go=[&](int p,long prev,long val,string expr){
            if(p==(int)num.size()){if(val==target)ans.push_back(expr);return;}
            for(int k=p;k<(int)num.size();++k){
                if(k>p&&num[p]=='0')break;
                long n=stoll(num.substr(p,k-p+1));
                if(p==0)go(k+1,n,n,num.substr(p,k-p+1));
                else {
                    go(k+1,n,val+n,expr+"+"+num.substr(p,k-p+1));
                    go(k+1,-n,val-n,expr+"-"+num.substr(p,k-p+1));
                    go(k+1,prev*n,val-prev+prev*n,expr+"*"+num.substr(p,k-p+1));
                }
            }
        };
        go(0,0,0,""); sort(ans.begin(),ans.end()); return ans;
    }
    vector<string> addOperatorsBrute(string num,int target) {
        vector<string> ans;
        auto evaluate=[&](const string& expr){
            long total=0,term=0,cur=0; char add='+',mul='+';
            for(size_t i=0;i<=expr.size();++i){
                if(i<expr.size()&&isdigit((unsigned char)expr[i])){cur=cur*10+(expr[i]-'0');continue;}
                if(mul=='*')term*=cur; else term=cur;
                if(i==expr.size()){total+=(add=='+'?term:-term);break;}
                if(expr[i]=='+'||expr[i]=='-'){
                    total+=(add=='+'?term:-term);term=0;add=expr[i];mul='+';
                } else mul='*';
                cur=0;
            }
            return total;
        };
        function<void(int,string)> go=[&](int pos,string expr){
            if(pos==(int)num.size()){if(evaluate(expr)==target)ans.push_back(expr);return;}
            for(int k=pos;k<(int)num.size();++k){
                if(k>pos&&num[pos]=='0')break;
                string seg=num.substr(pos,k-pos+1);
                if(pos==0)go(k+1,seg);
                else {go(k+1,expr+"+"+seg);go(k+1,expr+"-"+seg);go(k+1,expr+"*"+seg);}
            }
        };
        go(0,"");sort(ans.begin(),ans.end());ans.erase(unique(ans.begin(),ans.end()),ans.end());return ans;
    }
};
int main() {
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<pair<string,int>> tests={{"123",6},{"232",8},{"105",5},{"00",0}};
    Solution s;cout<<"282 Expression Add Operators\n";
    for(size_t i=0;i<tests.size();++i){
        auto a=s.addOperatorsDFS(tests[i].first,tests[i].second);
        auto b=s.addOperatorsBrute(tests[i].first,tests[i].second);
        cout<<"Case "<<i+1<<" dfs="<<a.size()<<" alternate="<<b.size()<<" MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}