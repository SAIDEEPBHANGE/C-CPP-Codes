#include <bits/stdc++.h>
using namespace std;
struct ListNode{int val;ListNode*next;ListNode(int x):val(x),next(nullptr){}};
class Solution {
 ListNode* merge(ListNode*a,ListNode*b){ListNode d(0),*t=&d;while(a&&b){if(a->val<b->val)t->next=a,a=a->next;else t->next=b,b=b->next;t=t->next;}t->next=a?a:b;return d.next;}
public:
 ListNode* heapMerge(vector<ListNode*>&v){auto cmp=[](ListNode*a,ListNode*b){return a->val>b->val;};priority_queue<ListNode*,vector<ListNode*>,decltype(cmp)>q(cmp);for(auto p:v)if(p)q.push(p);ListNode d(0),*t=&d;while(!q.empty()){auto p=q.top();q.pop();if(p->next)q.push(p->next);t->next=p;t=p;}t->next=nullptr;return d.next;}
 ListNode* divideMerge(vector<ListNode*>&v){if(v.empty())return nullptr;function<ListNode*(int,int)>f=[&](int l,int r)->ListNode*{if(l==r)return v[l];int m=(l+r)/2;return merge(f(l,m),f(m+1,r));};return f(0,v.size()-1);}
};
vector<ListNode*> build(vector<vector<int>>v){vector<ListNode*>r;for(auto&a:v){ListNode d(0),*t=&d;for(int x:a)t->next=new ListNode(x),t=t->next;r.push_back(d.next);}return r;}vector<int> vals(ListNode*p){vector<int>r;while(p)r.push_back(p->val),p=p->next;return r;}void show(vector<int>v){cout<<"[";for(int i=0;i<v.size();++i)cout<<(i?",":"")<<v[i];cout<<"]";}
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<vector<vector<int>>>tests={{{1,4,5},{1,3,4},{2,6}},{{},{-2,0,2}}, {}};Solution s;for(auto t:tests){auto a=vals(s.heapMerge(build(t))),b=vals(s.divideMerge(build(t)));cout<<"heap=";show(a);cout<<" divide-and-conquer=";show(b);cout<<" match="<<(a==b?"yes":"no")<<"\n";}}
