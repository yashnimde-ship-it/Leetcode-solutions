class Solution {
    int best = 0;                               // longest path (in edges) seen so far

    // Returns the height of this subtree (nodes on the longest downward path)
    // and updates best with the longest path that bends at this node.
    int height(TreeNode* node) {
        if (!node) return 0;                    // empty subtree has height 0
        int l = height(node->left);             // height of the left side
        int r = height(node->right);            // height of the right side
        best = max(best, l + r);                // path going down-left and down-right through node
        return 1 + max(l, r);                   // this node plus its taller side
    }
public:
    int diameterOfBinaryTree(TreeNode* root) {
        height(root);                           // one walk fills in best
        return best;
    }
};
