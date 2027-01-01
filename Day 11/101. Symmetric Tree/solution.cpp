class Solution {
    // Are these two subtrees mirror images of each other?
    bool mirror(TreeNode* a, TreeNode* b) {
        if (!a || !b) return a == b;            // both empty: mirror; only one empty: not
        return a->val == b->val                 // same number here,
            && mirror(a->left, b->right)        // outer pair matches,
            && mirror(a->right, b->left);       // and inner pair matches
    }
public:
    bool isSymmetric(TreeNode* root) {
        return mirror(root->left, root->right); // a tree is symmetric if its two halves mirror
    }
};
