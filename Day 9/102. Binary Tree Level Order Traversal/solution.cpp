class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> result;
        if (!root) return result;             // empty tree: no levels
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int size = q.size();              // nodes on the current level
            vector<int> level;
            level.reserve(size);              // exactly this level's count
            while (size--) {
                TreeNode* node = q.front();
                q.pop();
                level.push_back(node->val);
                if (node->left) q.push(node->left);    // children wait for the next level
                if (node->right) q.push(node->right);
            }
            result.push_back(move(level));    // move, don't copy
        }
        return result;
    }
};
