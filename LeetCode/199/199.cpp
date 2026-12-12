#include <bits/stdc++.h>
using namespace std;
struct TreeNode { int val; TreeNode *left,*right; TreeNode(int v=0):val(v),left(nullptr),right(nullptr){} };
class Solution {
public:
    vector<int> rightSideViewBFS(TreeNode* r) {
        vector<int> a; if(!r)return a;
        queue<TreeNode*> q; q.push(r);
        while(!q.empty()) {
            int z=q.size();
            for(int i=0;i<z;++i) {
                TreeNode* u=q.front(); q.pop();
                if(i==z-1)a.push_back(u->val);
                if(u->left)q.push(u->left);
                if(u->right)q.push(u->right);
            }
        }
        return a;
    }
    vector<int> rightSideViewDFS(TreeNode* r) {
        vector<int> a;
        function<void(TreeNode*,int)> go=[&](TreeNode*u,int d){
            if(!u)return;
            if(d==(int)a.size())a.push_back(u->val);
            go(u->right,d+1); go(u->left,d+1);
        };
        go(r,0); return a;
    }
};
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    vector<vector<int>> cases={{1,2,3,-1,5,-1,4},{1,-1,3},{},{1,2,3,4}};
    Solution s; cout<<"199 Binary Tree Right Side View\n";
    for(size_t t=0;t<cases.size();++t) {
        vector<TreeNode*> nodes(cases[t].size(),nullptr);
        for(size_t i=0;i<cases[t].size();++i) if(cases[t][i]!=-1) nodes[i]=new TreeNode(cases[t][i]);
        for(size_t i=0;i<nodes.size();++i) if(nodes[i]) {
            if(2*i+1<nodes.size())nodes[i]->left=nodes[2*i+1];
            if(2*i+2<nodes.size())nodes[i]->right=nodes[2*i+2];
        }
        TreeNode* r=nodes.empty()?nullptr:nodes[0];
        auto a=s.rightSideViewBFS(r),b=s.rightSideViewDFS(r);
        cout<<"Case "<<t+1<<" bfs=";for(int x:a)cout<<x<<' ';
        cout<<"dfs=";for(int x:b)cout<<x<<' ';
        cout<<"MATCH="<<(a==b?"YES":"NO")<<'\n';
        for(auto*p:nodes)delete p;
    }
}