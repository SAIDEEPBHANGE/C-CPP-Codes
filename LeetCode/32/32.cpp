#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 int stackMethod(string s){stack<int>q;q.push(-1);int best=0;for(int i=0;i<s.size();++i){if(s[i]=='(')q.push(i);else{q.pop();if(q.empty())q.push(i);else best=max(best,i-q.top());}}return best;}
 int dynamicProgramming(string s){vector<int>d(s.size());int best=0;for(int i=1;i<s.size();++i)if(s[i]==')'){if(s[i-1]=='(')d[i]=2+(i>=2?d[i-2]:0);else if(i-d[i-1]-1>=0&&s[i-d[i-1]-1]=='(')d[i]=d[i-1]+2+(i-d[i-1]-2>=0?d[i-d[i-1]-2]:0);best=max(best,d[i]);}return best;}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<string>tests={"(()", ")()())", "", "()(())"};Solution s;for(auto x:tests)cout<<'"'<<x<<"" stack="<<s.stackMethod(x)<<" dp="<<s.dynamicProgramming(x)<<"\n";}
