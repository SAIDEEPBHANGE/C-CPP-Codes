#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void moveZeroesTwoPointers(vector<int>& a) {
        int z=0;for(int i=0;i<(int)a.size();++i)if(a[i]!=0)a[z++]=a[i];
        while(z<(int)a.size())a[z++]=0;
    }
    void moveZeroesStableSwap(vector<int>& a) {
        int j=0;for(int i=0;i<(int)a.size();++i)if(a[i]!=0)swap(a[i],a[j++]);
    }
};
int main() {
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<vector<int>> tests={{0,1,0,3,12},{},{0},{4,0,3,0,1,5},{1,2,3}};
    Solution s;cout<<"283 Move Zeroes\n";
    for(size_t i=0;i<tests.size();++i){
        vector<int>a=tests[i],b=tests[i];s.moveZeroesTwoPointers(a);s.moveZeroesStableSwap(b);
        cout<<"Case "<<i+1<<" two=";for(int x:a)cout<<x<<' ';
        cout<<"swap=";for(int x:b)cout<<x<<' ';
        cout<<"MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}