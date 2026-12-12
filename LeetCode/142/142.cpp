#include <bits/stdc++.h>
using namespace std;
struct ListNode{int val;ListNode*next;ListNode(int x):val(x),next(nullptr){}};
class Solution {
public:
 ListNode* floyd(ListNode*h){ListNode*s=h,*f=h;do{if(!f||!f->next)return nullptr;s=s->next;f=f->next->next;}while(s!=f);s=h;while(s!=f)s=s->next,f=f->next;return s;}
 ListNode* hashSet(ListNode*h){unordered_set<ListNode*>seen;while(h){if(!seen.insert(h).second)return h;h=h->next;}return nullptr;}
};
ListNode*make(vector<int>a,int pos){ListNode d(0),*t=&d,*join=nullptr;for(int i=0;i<a.size();++i){t->next=new ListNode(a[i]);t=t->next;if(i==pos)join=t;}if(join)t->next=join;return d.next;}
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<pair<vector<int>,int>>tests={{{3,2,0,-4},1},{{1,2},0},{{1},-1},{{},-1}};Solution s;for(auto&[a,p]:tests){auto x=make(a,p),y=make(a,p);auto r=s.floyd(x),q=s.hashSet(y);cout<<"expected-index="<<p<<" Floyd="<<(r?to_string(r->val):"none")<<" set="<<(q?to_string(q->val):"none")<<" match="<<((r==nullptr)==(q==nullptr)&&(!r||r->val==q->val)?"yes":"no")<<"\n";}}
