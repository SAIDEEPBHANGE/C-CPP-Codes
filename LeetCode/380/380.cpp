#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> vals;
    unordered_map<int,int> pos;
    vector<int> vals2;
    unordered_map<int,int> pos2;
public:
    bool insertVectorMap(int x) {
        if(pos.count(x))return false;
        pos[x]=(int)vals.size();vals.push_back(x);return true;
    }
    bool removeVectorMap(int x) {
        if(!pos.count(x))return false;
        int i=pos[x],last=vals.back();vals[i]=last;pos[last]=i;vals.pop_back();pos.erase(x);return true;
    }
    int getRandomVectorMap() {
        if(vals.empty())return 0;
        static mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
        return vals[(int)(rng()%vals.size())];
    }
    bool insertLinearSet(int x) {
        if(find(vals2.begin(),vals2.end(),x)!=vals2.end())return false;
        vals2.push_back(x);pos2.clear();for(int i=0;i<(int)vals2.size();++i)pos2[vals2[i]]=i;return true;
    }
    bool removeLinearSet(int x) {
        auto it=find(vals2.begin(),vals2.end(),x);if(it==vals2.end())return false;
        vals2.erase(it);pos2.clear();for(int i=0;i<(int)vals2.size();++i)pos2[vals2[i]]=i;return true;
    }
    int getRandomLinearSet(){if(vals2.empty())return 0;static mt19937 rng(1234567);return vals2[rng()%vals2.size()];}
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<vector<pair<string,int>>> tests={
        {{"insert",1},{"remove",2},{"insert",2},{"getRandom",0},{"remove",1},{"insert",2},{"getRandom",0}},
        {{"insert",5},{"insert",5},{"remove",5},{"getRandom",0}}
    };
    cout<<"380 Insert Delete GetRandom O(1)\n";
    for(size_t t=0;t<tests.size();++t){
        Solution s;cout<<"Test "<<t+1<<": ";
        for(const auto& [operation,value]:tests[t]){
            if(operation=="insert"){
                bool a=s.insertVectorMap(value),b=s.insertLinearSet(value);
                cout<<"insert("<<value<<")="<<a<<"/"<<b<<' ';
            }else if(operation=="remove"){
                bool a=s.removeVectorMap(value),b=s.removeLinearSet(value);
                cout<<"remove("<<value<<")="<<a<<"/"<<b<<' ';
            }else{
                cout<<"getRandom="<<s.getRandomVectorMap()<<"/"<<s.getRandomLinearSet()<<' ';
            }
        }
        cout<<'\n';
    }
}