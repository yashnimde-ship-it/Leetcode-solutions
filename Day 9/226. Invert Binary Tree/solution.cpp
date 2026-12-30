class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root) return nullptr;            // empty tree: nothing to flip
        swap(root->left, root->right);        // mirror this node's two children
        invertTree(root->left);               // then mirror everything below
        invertTree(root->right);
        return root;                          // same root, now mirrored
    }
};
