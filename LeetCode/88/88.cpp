#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
 void backwards(vector<int>&a,int m,vector<int>&b,int n){int i=m-1,j=n-1,k=m+n-1;while(j>=0)a[k--]=(i>=0&&a[i]>b[j])?a[i--]:b[j--];}
 void extraBuffer(vector<int>&a,int m,vector<int>&b,int n){vector<int>x(a.begin(),a.begin()+m);int i=0,j=0;for(int k=0;k<m+n;++k)if(i<m&&(j>=n||x[i]<=b[j]))a[k]=x[i++];else a[k]=b[j++];}
};
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<tuple<vector<int>,int,vector<int>,int>>tests={{{1,2,3,0,0,0},3,{2,5,6},3},{{1},1,{},0},{{0},0,{1},1}};Solution s;for(auto [a,m,b,n]:tests){auto x=a,y=a;s.backwards(x,m,b,n);s.extraBuffer(y,m,b,n);cout<<"backward=";for(int v:x)cout<<v<<' ';cout<<" buffer=";for(int v:y)cout<<v<<' ';cout<<" match="<<(x==y?"yes":"no")<<"\n";}}
