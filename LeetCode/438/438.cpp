#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> ans;
        if(p.size()>s.size()) return ans;
        vector<int> need(26),have(26);
        for(char c:p)++need[c-'a'];
        for(int i=0;i<(int)p.size();++i)++have[s[i]-'a'];
        if(have==need)ans.push_back(0);
        for(int i=(int)p.size();i<(int)s.size();++i){
            --have[s[i-(int)p.size()]-'a'];++have[s[i]-'a'];
            if(have==need)ans.push_back(i-(int)p.size()+1);
        }
        return ans;
    }
    vector<int> findAnagramsSort(string s,string p) {
        vector<int> ans;
        if(p.size()>s.size()) return ans;
        string target=p;sort(target.begin(),target.end());
        for(int i=0;i+(int)p.size()<= (int)s.size();++i){
            string w=s.substr(i,p.size());
            sort(w.begin(),w.end());
            if(w==target)ans.push_back(i);
        }
        return ans;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s;
    vector<pair<string,string>> tests={{"cbaebabacd","abc"},{"abab","ab"},{"leetcode","eo"},{"a","a"},{"baa","aa"}};
    cout<<"Problem 438 - Find All Anagrams in a String\n";
    for(int i=0;i<(int)tests.size();++i){
        auto a=s.findAnagrams(tests[i].first,tests[i].second);
        auto b=s.findAnagramsSort(tests[i].first,tests[i].second);
        cout<<"Case "<<i+1<<": sliding=";
        for(int x:a)cout<<x<<" ";
        cout<<"; sort=";
        for(int x:b)cout<<x<<" ";
        cout<<"; match="<<(a==b?"yes":"NO")<<'\n';
    }
}