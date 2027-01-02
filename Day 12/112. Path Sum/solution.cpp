class Solution {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) return false;                      // empty spot: no path here
        targetSum -= root->val;                       // what is still needed below this node
        if (!root->left && !root->right) return targetSum == 0; // leaf: did we hit exactly 0?
        // try the left branch first; || stops early if it already worked
        return hasPathSum(root->left, targetSum) || hasPathSum(root->right, targetSum);
    }
};
