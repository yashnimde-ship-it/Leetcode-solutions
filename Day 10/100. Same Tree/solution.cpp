class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        if (!p || !q) return p == q;           // both empty: same; only one empty: different
        return p->val == q->val                // same number here,
            && isSameTree(p->left, q->left)    // same left side,
            && isSameTree(p->right, q->right); // and same right side
    }
};
