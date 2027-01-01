class Solution {
    // Every value in this subtree must be strictly between lo and hi.
    bool valid(TreeNode* node, long long lo, long long hi) {
        if (!node) return true;                              // empty subtree is fine
        if (node->val <= lo || node->val >= hi) return false; // outside the allowed window
        return valid(node->left, lo, node->val)              // left side: below this value
            && valid(node->right, node->val, hi);            // right side: above this value
    }
public:
    bool isValidBST(TreeNode* root) {
        return valid(root, LLONG_MIN, LLONG_MAX);            // long long so INT_MIN/INT_MAX values still fit inside
    }
};
