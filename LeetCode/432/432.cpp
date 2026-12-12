#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> allOneScan(vector<string> operations) {
        unordered_map<string,int> cnt;
        vector<string> out;
        for(auto &op:operations){
            if(op[0]=='+'||op[0]=='-'){char sign=op[0]; string key=op.substr(1); cnt[key]+=sign=='+'?1:-1;if(cnt[key]<=0)cnt.erase(key);}
            else if(op=="min"){string mn;int best=INT_MAX;for(auto &p:cnt)if(p.second<best)best=p.second,mn=p.first;out.push_back(mn);}
            else if(op=="max"){string mx;int best=INT_MIN;for(auto &p:cnt)if(p.second>best)best=p.second,mx=p.first;out.push_back(mx);}
        }
        return out;
    }
    vector<string> allOneBucket(vector<string> operations) {
        unordered_map<string,int> cnt;
        map<int,unordered_set<string>> buckets;
        vector<string> out;
        for(auto &op:operations){
            if(op[0]=='+'||op[0]=='-'){
                char sign=op[0];string key=op.substr(1);int old=cnt[key];
                if(old>0)buckets[old].erase(key);
                int now=old+(sign=='+'?1:-1);
                if(now>0)cnt[key]=now,buckets[now].insert(key); else cnt.erase(key);
            } else if(op=="min"){
                string mn="";
                for(auto &p:buckets)if(!p.second.empty()){mn=*p.second.begin();break;}
                out.push_back(mn);
            } else if(op=="max"){
                string mx="";
                for(auto it=buckets.rbegin();it!=buckets.rend();++it)if(!it->second.empty()){mx=*it->second.begin();break;}
                out.push_back(mx);
            }
        }
        return out;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s;
    vector<vector<string>> tests={
        {"+hello","+hello","+world","-hello","min","max","-world","-world","min","max"},
        {"+a","+b","+b","max","-b","min","+c","max","-a","-c","min","max"},
        {"min","max","+x","max","-x","min"}
    };
    cout<<"Problem 432 - All O`one Data Structure\n";
    for(int i=0;i<(int)tests.size();++i){
        auto a=s.allOneScan(tests[i]),b=s.allOneBucket(tests[i]);
        cout<<"Case "<<i+1<<": ";
        for(int j=0;j<(int)a.size();++j)cout<<(j?",":"")<<a[j]<<"["<<b[j]<<"]";
        cout<<" match="<<(a==b?"yes":"NO")<<'\n';
    }
}