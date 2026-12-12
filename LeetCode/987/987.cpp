#include <bits/stdc++.h>
using namespace std;
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};
class Solution {
public:
    vector<vector<int>> verticalTraversalDFS(TreeNode* root) {
        map<int, vector<tuple<int, int, int>>> columns;
        function<void(TreeNode*, int, int)> dfs = [&](TreeNode* node, int col, int row) {
            if (!node) return;
            columns[col].push_back({row, node->val, col});
            dfs(node->left, col - 1, row + 1);
            dfs(node->right, col + 1, row + 1);
        };
        dfs(root, 0, 0);
        vector<vector<int>> answer;
        for (auto &[col, values] : columns) {
            sort(values.begin(), values.end(), [](const auto& a, const auto& b) {
                if (get<0>(a) != get<0>(b)) return get<0>(a) < get<0>(b);
                return get<1>(a) < get<1>(b);
            });
            vector<int> column;
            for (auto &v : values) column.push_back(get<1>(v));
            answer.push_back(column);
        }
        return answer;
    }
    vector<vector<int>> verticalTraversalBFS(TreeNode* root) {
        map<int, vector<pair<int, int>>> columns;
        queue<tuple<TreeNode*, int, int>> q;
        if (root) q.push({root, 0, 0});
        while (!q.empty()) {
            auto [node, col, row] = q.front(); q.pop();
            columns[col].push_back({row, node->val});
            if (node->left) q.push({node->left, col - 1, row + 1});
            if (node->right) q.push({node->right, col + 1, row + 1});
        }
        vector<vector<int>> answer;
        for (auto &[col, values] : columns) {
            sort(values.begin(), values.end());
            vector<int> column;
            for (auto &[row, value] : values) column.push_back(value);
            answer.push_back(column);
        }
        return answer;
    }
};
bool equalTraversal(const vector<vector<int>>& a, const vector<vector<int>>& b) { return a == b; }
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<vector<int>> values = {{3, 9, 20, -1, -1, 15, 7},
                                  {1, 2, 3, 4, 5, 6, 7},
                                  {1, -1, 2, -1, -1, -1, 3}};
    cout << "987 Vertical Order Traversal\n";
    for (int t = 0; t < (int)values.size(); ++t) {
        TreeNode* root = new TreeNode(values[t][0]);
        if (values[t][1] >= 0) root->left = new TreeNode(values[t][1]);
        if (values[t][2] >= 0) root->right = new TreeNode(values[t][2]);
        if (root->left && values[t][3] >= 0) root->left->left = new TreeNode(values[t][3]);
        if (root->left && values[t][4] >= 0) root->left->right = new TreeNode(values[t][4]);
        if (root->right && values[t][5] >= 0) root->right->left = new TreeNode(values[t][5]);
        if (root->right && values[t][6] >= 0) root->right->right = new TreeNode(values[t][6]);
        Solution solution;
        auto a = solution.verticalTraversalDFS(root);
        auto b = solution.verticalTraversalBFS(root);
        cout << "Test " << t + 1 << ": dfs=";
        for (auto& column : a) { cout << '['; for (int x : column) cout << x << ','; cout << ']'; }
        cout << " bfs=" << (equalTraversal(a, b) ? "MATCH" : "DIFFER") << '\n';
    }
    return 0;
}