#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 vector<int> libraryBounds(vector<int>&a,int x){auto l=lower_bound(a.begin(),a.end(),x);if(l==a.end()||*l!=x)return{-1,-1};auto r=upper_bound(l,a.end(),x);return{int(l-a.begin()),int(r-a.begin())-1};}
 vector<int> manualBinarySearch(vector<int>&a,int x){int l=0,r=(int)a.size()-1;while(l<=r){int m=l+(r-l)/2;if(a[m]<x)l=m+1;else r=m-1;}if(l==a.size()||a[l]!=x)return{-1,-1};int first=l;r=a.size()-1;while(l<=r){int m=l+(r-l)/2;if(a[m]<=x)l=m+1;else r=m-1;}return{first,r};}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<pair<vector<int>,int>>tests={{{5,7,7,8,8,10},8},{{5,7,7,8,8,10},6},{{},0},{{1},1}};Solution s;for(auto&[a,x]:tests){auto p=s.libraryBounds(a,x),q=s.manualBinarySearch(a,x);cout<<x<<" bounds=["<<p[0]<<","<<p[1]<<"] binary=["<<q[0]<<","<<q[1]<<"] match="<<(p==q?"yes":"no")<<"\n";}}
