#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> palindromePairsHash(vector<string>& words) {
        unordered_map<string,int> pos;for(int i=0;i<(int)words.size();++i)pos[words[i]]=i;
        vector<vector<int>> a;
        auto pal=[&](string&s,int l,int r){while(l<r&&s[l]==s[r])++l,--r;return l>=r;};
        for(int i=0;i<(int)words.size();++i)for(int j=0;j<(int)words.size();++j)if(i!=j&&pal(words[i]+words[j],0,(int)(words[i]+words[j]).size()-1))a.push_back({i,j});
        sort(a.begin(),a.end());return a;
    }
    vector<vector<int>> palindromePairsReverse(vector<string>& words) {
        unordered_map<string,int> pos;vector<vector<int>>a;
        for(int i=0;i<(int)words.size();++i){string r=words[i];reverse(r.begin(),r.end());pos[r]=i;}
        auto pal=[](const string&s){string r=s;reverse(r.begin(),r.end());return s==r;};
        for(int i=0;i<(int)words.size();++i)for(int k=0;k<= (int)words[i].size();++k){
            string left=words[i].substr(0,k),right=words[i].substr(k);
            if(pal(left)){string rev=right;reverse(rev.begin(),rev.end());if(pos.count(rev)&&pos[rev]!=i)a.push_back({pos[rev],i});}
            if(k&&(pal(right))){string rev=left;reverse(rev.begin(),rev.end());if(pos.count(rev)&&pos[rev]!=i)a.push_back({i,pos[rev]});}
        }
        sort(a.begin(),a.end());a.erase(unique(a.begin(),a.end()),a.end());return a;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<vector<string>>tests={{"abcd","dcba","lls","s","sssll"},{"bat","tab","cat"},{"a",""}};
    Solution s;cout<<"336 Palindrome Pairs\n";
    for(size_t i=0;i<tests.size();++i){auto a=s.palindromePairsHash(tests[i]),b=s.palindromePairsReverse(tests[i]);cout<<"Case "<<i+1<<" hash="<<a.size()<<" reverse="<<b.size()<<" MATCH="<<(a==b?"YES":"NO")<<'\n';}
}