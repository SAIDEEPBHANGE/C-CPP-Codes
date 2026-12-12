#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> lfuBucket(vector<vector<int>> ops) {
        struct Node{int key,value,freq;};
        unordered_map<int,pair<int,int>> data;
        vector<int> out;
        int capacity=(int)ops[0][0];
        unordered_map<int,unordered_map<int,int>> freq; // key -> (freq,value via data)
        unordered_map<int,unordered_set<int>> sets;
        unordered_map<int,long long> tick;
        long long time=0;
        for(int i=1;i<(int)ops.size();++i){
            int op=ops[i][0];
            if(op==1){
                int key=ops[i][1],value=ops[i][2];
                if(capacity==0)continue;
                if(!data.count(key)&&data.size()==(size_t)capacity){
                    int mf=INT_MAX;for(auto &p:data)mf=min(mf,p.second.first);
                    int victim=-1;long long oldest=LLONG_MAX;
                    for(auto &p:data)if(p.second.first==mf&&tick[p.first]<oldest)oldest=tick[p.first],victim=p.first;
                    data.erase(victim);tick.erase(victim);
                }
                if(data.count(key)){data[key].first++;data[key].second=value;}
                else data[key]={1,value};
                tick[key]=++time;
            } else if(op==2){
                int key=ops[i][1];
                if(!data.count(key)){out.push_back(-1);continue;}
                out.push_back(data[key].second);
                ++data[key].first;tick[key]=++time;
            }
        }
        return out;
    }
    vector<int> lfuSorted(vector<vector<int>> ops) {
        struct Entry{int value,freq;long long tick;};
        unordered_map<int,Entry> data;
        vector<int> out;
        int capacity=ops[0][0];long long time=0;
        for(int i=1;i<(int)ops.size();++i){
            int op=ops[i][0];
            if(op==1){
                int key=ops[i][1],value=ops[i][2];
                if(capacity==0)continue;
                if(!data.count(key)&&data.size()==(size_t)capacity){
                    int victim=-1;int mf=INT_MAX;long long oldest=LLONG_MAX;
                    for(auto &p:data)if(p.second.freq<mf||(p.second.freq==mf&&p.second.tick<oldest))mf=p.second.freq,oldest=p.second.tick,victim=p.first;
                    data.erase(victim);
                }
                if(data.count(key))data[key].value=value,++data[key].freq;else data[key]={value,1,0};
                data[key].tick=++time;
            } else if(op==2){
                int key=ops[i][1];
                if(!data.count(key)){out.push_back(-1);continue;}
                out.push_back(data[key].value);++data[key].freq;data[key].tick=++time;
            }
        }
        return out;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s;
    vector<vector<vector<int>>> tests={
        {{2},{1,1,1},{1,2,2},{2,1},{1,3,3},{2,2},{2,3},{1,4,4},{2,1},{2,3},{2,4}},
        {{1},{1,1,10},{2,1},{1,2,20},{2,2},{2,3}},
        {{0},{1,1,1},{2,1}}
    };
    cout<<"Problem 460 - LFU Cache\n";
    for(int i=0;i<(int)tests.size();++i){
        auto a=s.lfuBucket(tests[i]),b=s.lfuSorted(tests[i]);
        cout<<"Case "<<i+1<<": bucket=";for(int x:a)cout<<x<<" ";
        cout<<"; scan=";for(int x:b)cout<<x<<" ";
        cout<<"; match="<<(a==b?"yes":"NO")<<'\n';
    }
}