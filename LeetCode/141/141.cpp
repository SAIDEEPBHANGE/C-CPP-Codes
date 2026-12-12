#include <bits/stdc++.h>
using namespace std;
struct ListNode{int val;ListNode*next;ListNode(int x):val(x),next(nullptr){}};
class Solution {
public:
 bool floyd(ListNode*h){ListNode*s=h,*f=h;while(f&&f->next){s=s->next;f=f->next->next;if(s==f)return true;}return false;}
 bool visitedSet(ListNode*h){unordered_set<ListNode*>seen;while(h){if(!seen.insert(h).second)return true;h=h->next;}return false;}
};
ListNode*make(vector<int>a,int pos){ListNode d(0),*t=&d,*join=nullptr;for(int i=0;i<a.size();++i){t->next=new ListNode(a[i]);t=t->next;if(i==pos)join=t;}if(join)t->next=join;return d.next;}
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<pair<vector<int>,int>>tests={{{3,2,0,-4},1},{{1,2},0},{{1},-1},{{},-1}};Solution s;for(auto&[a,p]:tests){auto x=make(a,p),y=make(a,p);cout<<"pos="<<p<<" Floyd="<<s.floyd(x)<<" visited-set="<<s.visitedSet(y)<<"\n";}}
