#include <bits/stdc++.h>
using namespace std;
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x):val(x),left(nullptr),right(nullptr){}
};
class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        int diameter=0;
        function<int(TreeNode*)> dfs=[&](TreeNode* p){
            if(!p)return 0;
            int l=dfs(p->left),r=dfs(p->right);
            diameter=max(diameter,l+r);
            return 1+max(l,r);
        };
        dfs(root);return diameter;
    }
    int diameterOfBinaryTreeIterative(TreeNode* root) {
        if(!root)return 0;
        unordered_map<TreeNode*,int> height;
        vector<TreeNode*> stack={root};vector<TreeNode*> order;
        while(!stack.empty()){
            TreeNode* p=stack.back();stack.pop_back();order.push_back(p);
            if(p->left)stack.push_back(p->left);
            if(p->right)stack.push_back(p->right);
        }
        int diameter=0;
        for(auto it=order.rbegin();it!=order.rend();++it){
            TreeNode* p=*it;
            int l=p->left?height[p->left]:0,r=p->right?height[p->right]:0;
            diameter=max(diameter,l+r);height[p]=1+max(l,r);
        }
        return diameter;
    }
};
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    Solution s;
    vector<unique_ptr<TreeNode>> keep;
    cout<<"Problem 543 - Diameter of Binary Tree\n";
    for(int i=0;i<4;++i){
        if(i==0){
            TreeNode* r=new TreeNode(1);r->left=new TreeNode(2);r->left->left=new TreeNode(4);r->left->right=new TreeNode(5);r->right=new TreeNode(3);
            int a=s.diameterOfBinaryTree(r),b=s.diameterOfBinaryTreeIterative(r);
            cout<<"Case "<<i+1<<": recursion="<<a<<", iterative="<<b<<" match="<<(a==b?"yes":"NO")<<'\n';
        }else if(i==1){
            TreeNode* r=new TreeNode(1);r->right=new TreeNode(2);r->right->right=new TreeNode(3);r->right->right->right=new TreeNode(4);
            int a=s.diameterOfBinaryTree(r),b=s.diameterOfBinaryTreeIterative(r);
            cout<<"Case "<<i+1<<": recursion="<<a<<", iterative="<<b<<" match="<<(a==b?"yes":"NO")<<'\n';
        }else if(i==2){
            TreeNode* r=new TreeNode(1);
            int a=s.diameterOfBinaryTree(r),b=s.diameterOfBinaryTreeIterative(r);
            cout<<"Case "<<i+1<<": recursion="<<a<<", iterative="<<b<<" match="<<(a==b?"yes":"NO")<<'\n';
        }else{
            int a=s.diameterOfBinaryTree(nullptr),b=s.diameterOfBinaryTreeIterative(nullptr);
            cout<<"Case "<<i+1<<": recursion="<<a<<", iterative="<<b<<" match="<<(a==b?"yes":"NO")<<'\n';
        }
    }
}