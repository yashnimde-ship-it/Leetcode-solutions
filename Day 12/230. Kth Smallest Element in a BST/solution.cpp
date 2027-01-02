class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        vector<TreeNode*> st;                         // nodes waiting to be visited
        TreeNode* cur = root;
        while (true) {
            while (cur) {                             // slide down to the smallest value
                st.push_back(cur);
                cur = cur->left;
            }
            cur = st.back();                          // smallest value not yet counted
            st.pop_back();
            if (--k == 0) return cur->val;            // that was the k-th: stop right away
            cur = cur->right;                         // next come the values just above it
        }
    }
};
