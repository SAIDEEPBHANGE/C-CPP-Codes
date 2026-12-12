#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findDuplicateFloyd(vector<int>& a) {
        int slow=a[0],fast=a[0];
        do{slow=a[slow];fast=a[a[fast]];}while(slow!=fast);
        slow=a[0];while(slow!=fast){slow=a[slow];fast=a[fast];}
        return slow;
    }
    int findDuplicateSort(vector<int>& a) {
        vector<int>b=a;sort(b.begin(),b.end());
        for(int i=1;i<(int)b.size();++i)if(b[i]==b[i-1])return b[i];
        return -1;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    vector<vector<int>> tests={{1,3,4,2,2},{3,1,3,4,2},{1,1},{1,2,3,4,4}};
    Solution s;cout<<"287 Find the Duplicate Number\n";
    for(size_t i=0;i<tests.size();++i){
        int a=s.findDuplicateFloyd(tests[i]),b=s.findDuplicateSort(tests[i]);
        cout<<"Case "<<i+1<<" floyd="<<a<<" sort="<<b<<" MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}