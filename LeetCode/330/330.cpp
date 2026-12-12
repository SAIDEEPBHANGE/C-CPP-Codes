#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minPatchesGreedy(vector<int>& a,int n) {
        long miss=1;int ans=0,i=0;
        while(miss<=n){if(i<(int)a.size()&&a[i]<=miss)miss+=a[i++];else{miss+=miss;++ans;}}
        return ans;
    }
    int minPatchesReachable(vector<int>& a,int n) {
        vector<char> reach(n+1);reach[0]=1;
        for(int x:a) if(x<=n)for(int v=n-x;v>=0;--v)if(reach[v])reach[v+x]=1;
        int ans=0;
        for(int x=1;x<=n;)if(reach[x])++x;else{ans++;vector<char> nr(n+1);for(int v=0;v<=n;++v)if(reach[v]){nr[v]=1;if(v+x<=n)nr[v+x]=1;}reach.swap(nr);}
        return ans;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<pair<vector<int>,int>> tests={{{1,3},6},{{1,5,10},20},{{1,2,2},5},{{},7}};
    Solution s;cout<<"330 Patching Array\n";
    for(size_t i=0;i<tests.size();++i){int a=s.minPatchesGreedy(tests[i].first,tests[i].second),b=s.minPatchesReachable(tests[i].first,tests[i].second);cout<<"Case "<<i+1<<" greedy="<<a<<" reachable="<<b<<" MATCH="<<(a==b?"YES":"NO")<<'\n';}
}