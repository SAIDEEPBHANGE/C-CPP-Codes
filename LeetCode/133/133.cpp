#include <bits/stdc++.h>
using namespace std;
struct Node{int val;vector<Node*>neighbors;Node():val(0){}Node(int x):val(x){}};
class Solution {
public:
 Node* cloneDFS(Node*node){unordered_map<Node*,Node*>m;function<Node*(Node*)>f=[&](Node*x)->Node*{if(!x)return nullptr;if(m.count(x))return m[x];Node*y=new Node(x->val);m[x]=y;for(auto n:x->neighbors)y->neighbors.push_back(f(n));return y;};return f(node);}
 Node* cloneBFS(Node*node){if(!node)return nullptr;unordered_map<Node*,Node*>m;m[node]=new Node(node->val);queue<Node*>q;q.push(node);while(!q.empty()){Node*x=q.front();q.pop();for(Node*n:x->neighbors){if(!m.count(n)){m[n]=new Node(n->val);q.push(n);}m[x]->neighbors.push_back(m[n]);}}return m[node];}
};
Node* build(vector<vector<int>>a){if(a.empty())return nullptr;vector<Node*>v;for(int i=0;i<a.size();++i)v.push_back(new Node(i+1));for(int i=0;i<a.size();++i)for(int j:a[i])v[i]->neighbors.push_back(v[j-1]);return v[0];}
vector<vector<int>> serialize(Node*x){vector<vector<int>>o;if(!x)return o;unordered_map<Node*,int>id;queue<Node*>q;q.push(x);id[x]=0;while(!q.empty()){auto p=q.front();q.pop();o.resize(max(o.size(),(size_t)id[p]+1));o[id[p]].push_back(p->val);for(auto n:p->neighbors){o[id[p]].push_back(n->val);if(!id.count(n)){id[n]=id.size();q.push(n);}}sort(o[id[p]].begin()+1,o[id[p]].end());}return o;}
int main(){ios_base::sync_with_stdio(false);cin.tie(NULL);vector<vector<vector<int>>>tests={{{2,4},{1,3},{2,4},{1,3}},{{}}, {}};Solution s;for(auto a:tests){auto x=serialize(s.cloneDFS(build(a))),y=serialize(s.cloneBFS(build(a)));cout<<"DFS clone="<<x.size()<<" nodes BFS clone="<<y.size()<<" nodes match="<<(x==y?"yes":"no")<<"\n";}}
