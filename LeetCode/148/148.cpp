#include <bits/stdc++.h>
using namespace std;
struct ListNode{int val;ListNode*next;ListNode(int x):val(x),next(nullptr){}};
class Solution {
 ListNode* merge(ListNode*a,ListNode*b){ListNode d(0),*t=&d;while(a&&b){if(a->val<=b->val)t->next=a,a=a->next;else t->next=b,b=b->next;t=t->next;}t->next=a?a:b;return d.next;}
public:
 ListNode* mergeSort(ListNode*h){if(!h||!h->next)return h;ListNode*s=h,*f=h->next;while(f&&f->next)s=s->next,f=f->next->next;ListNode*r=s->next;s->next=nullptr;return merge(mergeSort(h),mergeSort(r));}
 ListNode* arraySort(ListNode*h){vector<int>a;for(auto p=h;p;p=p->next)a.push_back(p->val);sort(a.begin(),a.end());ListNode d(0),*t=&d;for(int x:a)t->next=new ListNode(x),t=t->next;return d.next;}
};
ListNode*build(vector<int>a){ListNode d(0),*t=&d;for(int x:a)t->next=new ListNode(x),t=t->next;return d.next;}vector<int>vals(ListNode*p){vector<int>a;while(p)a.push_back(p->val),p=p->next;return a;}
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<vector<int>>tests={{4,2,1,3},{-1,5,3,4,0},{},{1}};Solution s;for(auto a:tests){auto x=vals(s.mergeSort(build(a))),y=vals(s.arraySort(build(a)));cout<<"merge-sort=";for(int v:x)cout<<v<<' ';cout<<" array-sort=";for(int v:y)cout<<v<<' ';cout<<" match="<<(x==y?"yes":"no")<<"\n";}}
