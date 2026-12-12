#include <bits/stdc++.h>
using namespace std;
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};
class Solution {
    int dfsA(TreeNode* node) {
        if (!node) return 1;
        int left = dfsA(node->left);
        int right = dfsA(node->right);
        if (left == 0 || right == 0) { ++aCameras; return 2; }
        if (left == 2 || right == 2) return 1;
        return 0;
    }
    int dfsB(TreeNode* node) {
        if (!node) return 2;
        int left = dfsB(node->left);
        int right = dfsB(node->right);
        if (left == 0 || right == 0) { ++bCameras; return 1; }
        if (left == 1 || right == 1) return 0;
        return 2;
    }
    int aCameras = 0, bCameras = 0;
public:
    int minCameraCover1(TreeNode* root) {
        aCameras = 0;
        if (dfsA(root) == 0) ++aCameras;
        return aCameras;
    }
    int minCameraCover2(TreeNode* root) {
        bCameras = 0;
        if (dfsB(root) == 2) ++bCameras;
        return bCameras;
    }
};
TreeNode* makeExample1() {
    TreeNode* r = new TreeNode(0);
    r->left = new TreeNode(0);
    r->left->left = new TreeNode(0);
    r->left->right = new TreeNode(0);
    return r;
}
TreeNode* makeExample2() {
    TreeNode* r = new TreeNode(0);
    r->left = new TreeNode(0);
    r->left->left = new TreeNode(0);
    r->left->left->left = new TreeNode(0);
    r->left->left->left->left = new TreeNode(0);
    return r;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout << "968 Binary Tree Cameras\n";
    vector<TreeNode*> tests = {makeExample1(), makeExample2(), new TreeNode(0)};
    for (int i = 0; i < (int)tests.size(); ++i) {
        Solution solution;
        int a = solution.minCameraCover1(tests[i]);
        int b = solution.minCameraCover2(tests[i]);
        cout << "Test " << i + 1 << ": dfs-states=" << a
             << " dp-states=" << b
             << " comparison=" << (a == b ? "MATCH" : "DIFFER") << '\n';
    }
    return 0;
}