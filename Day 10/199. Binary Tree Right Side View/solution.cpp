class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        vector<int> view;
        dfs(root, 0, view);
        return view;
    }

private:
    void dfs(TreeNode* node, int depth, vector<int>& view) {
        if (!node) return;
        if (depth == (int)view.size())         // first node we meet on this level
            view.push_back(node->val);         // is the rightmost one, because we go right first
        dfs(node->right, depth + 1, view);
        dfs(node->left, depth + 1, view);
    }
};
