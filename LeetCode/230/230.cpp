#include <bits/stdc++.h>
using namespace std;
struct TreeNode { int val; TreeNode *left,*right; TreeNode(int v):val(v),left(nullptr),right(nullptr){} };
class Solution {
public:
    int kthSmallestInorder(TreeNode* r,int k) {
        int ans=0;
        function<void(TreeNode*)> go=[&](TreeNode*u){if(!u||k<=0)return;go(u->left);if(--k==0)ans=u->val;go(u->right);};
        go(r); return ans;
    }
    int kthSmallestIterative(TreeNode* r,int k) {
        stack<TreeNode*> st;
        while(r||!st.empty()) {
            while(r){st.push(r);r=r->left;}
            r=st.top();st.pop();
            if(--k==0)return r->val;
            r=r->right;
        }
        return 0;
    }
};
int main() {
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s; TreeNode* r=new TreeNode(3);r->left=new TreeNode(1);r->right=new TreeNode(4);r->left->right=new TreeNode(2);
    vector<int> ks={1,3,4};
    cout<<"230 Kth Smallest Element in a BST\n";
    for(size_t i=0;i<ks.size();++i) {
        int a=s.kthSmallestInorder(r,ks[i]),b=s.kthSmallestIterative(r,ks[i]);
        cout<<"Case "<<i+1<<" inorder="<<a<<" iterative="<<b<<" MATCH="<<(a==b?"YES":"NO")<<'\n';
    }
}