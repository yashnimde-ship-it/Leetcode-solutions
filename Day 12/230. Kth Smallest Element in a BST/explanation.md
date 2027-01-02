# 230. Kth Smallest Element in a BST (Medium)

## 1. Problem in simple words
You get the `root` of a **binary search tree (BST)** and a number `k`. Return the **k-th smallest** value in the tree (counting from 1, so `k = 1` means the smallest).

A BST follows one rule at every node: everything in its **left** subtree is smaller, everything in its **right** subtree is bigger (you checked this rule in 98. Validate Binary Search Tree yesterday). The tree has 1 to 10,000 nodes, and `k` is always between 1 and the number of nodes.

## 2. Example
```
      3
     / \
    1   4          k = 1 → 1
     \
      2

          5
         / \
        3   6
       / \             k = 3 → 3
      2   4            (sorted values: 1, 2, 3, 4, 5, 6)
     /
    1
```

## 3. Brute force
A first idea: ignore the BST rule. Collect every value into a vector, sort it, and take position `k - 1`.

Steps:
- Visit every node and push its value into a vector.
- Sort the vector.
- Return `vals[k - 1]`.

```cpp
void collect(TreeNode* node, vector<int>& vals) {
    if (!node) return;
    vals.push_back(node->val);
    collect(node->left, vals);
    collect(node->right, vals);
}
int kthSmallest(TreeNode* root, int k) {
    vector<int> vals;
    collect(root, vals);
    sort(vals.begin(), vals.end());
    return vals[k - 1];
}
```
- `void collect(TreeNode* node, vector<int>& vals) {`: visits `node` and its subtrees; `vals` is passed by reference (`&`) so all calls fill the same vector.
- `if (!node) return;`: an empty spot adds nothing.
- `vals.push_back(node->val);`: save this node's value.
- `collect(node->left, vals);`: then everything on the left.
- `collect(node->right, vals);`: and everything on the right.
- `}`: end of the helper.
- `int kthSmallest(TreeNode* root, int k) {`: the function LeetCode calls.
- `vector<int> vals;`: empty list of values.
- `collect(root, vals);`: fill it with all n values, in no useful order.
- `sort(vals.begin(), vals.end());`: sort from small to large.
- `return vals[k - 1];`: vectors start at index 0, so the k-th smallest is at `k - 1`.
- `}`: end of the function.

**Why it's slow:** it visits all n nodes, stores all n values and sorts them: O(n log n) time and O(n) memory, even when `k = 1` and the answer is just the leftmost node. It also throws away the BST's ordering, which is free information.

Analogy: a library keeps its books in order on the shelves. To find the 3rd book alphabetically, the brute force pulls every book off every shelf, piles them on the floor, sorts the pile and counts to three.

## 4. Optimized logic
A BST already **is** sorted, in a hidden way: reading it **left subtree → node → right subtree** (this is called an **in-order traversal**) gives the values from smallest to largest. So walk the tree in that order, count nodes as you visit them, and **stop at the k-th one**.

To stop the moment we find it, we write the in-order walk with **our own stack** instead of recursion:
1. From the current node, go left as far as you can, pushing each node on the stack. The last one pushed is the smallest value not yet counted.
2. Pop the top node. This is the next value in sorted order. Count it: if it's the k-th, return it.
3. Move to its right child (the values just bigger than it) and repeat from step 1.

Why this is better:
- **Runtime:** we visit only about `h + k` nodes (h = height) and never sort. For `k = 1` in a balanced tree of 10,000 nodes, that's around 14 nodes instead of 10,000.
- **Memory:** the stack holds at most one path from the root, O(h), not all n values. A `vector` as the stack is faster and leaner than `std::stack` (which uses a `deque` underneath).
- **Early exit:** with a loop, `return` ends everything at once. With recursion, you'd need extra flags to unwind all the calls.

Analogy: an ordered bookshelf. You start at the far left end and read the spines one by one, counting "1, 2, 3". At three you stop. You never touch the rest of the shelf.

## 5. Key concepts
- **BST property:** left subtree < node < right subtree, at every node. *Why it helps here:* it means the tree already holds the values in sorted order. *Analogy:* a family tree where every younger sibling sits on the left; reading left to right gives ages in order.
- **In-order traversal (left, node, right):** the visiting order that lists a BST's values from smallest to largest. *Why it helps here:* the k-th node visited is exactly the k-th smallest. *Analogy:* reading a number line from left to right.
- **Explicit stack (iterative DFS):** a `vector<TreeNode*>` that remembers the nodes we went past on the way down, so we can come back to them. *Why it helps here:* it replaces recursion, lets us stop with a plain `return`, and avoids function-call overhead. *Analogy:* dropping breadcrumbs on the way down a trail so you can walk back to each fork.
- **"Go left as far as possible":** the leftmost node of any subtree is its smallest value. *Why it helps here:* it finds the next value in order each time. *Analogy:* in a sorted queue, the first person is always the shortest.
- **Early stopping with `--k`:** count down instead of up. *Why it helps here:* one variable, no extra counter, and `--k == 0` says "this is the one". *Analogy:* a countdown to a rocket launch; you act when it reaches zero.

## 6. Code
```cpp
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
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wants the code in a class called `Solution`.
- `public:`: LeetCode's test code can call the function below.
- `int kthSmallest(TreeNode* root, int k) {`: returns the k-th smallest value. `root` points to the top node; `k` is a copy, so we can count it down freely.
- `vector<TreeNode*> st;                         // nodes waiting to be visited`: our stack. It holds pointers to nodes we passed on the way down and still need to visit. `push_back` adds to the top, `back()` reads the top, `pop_back()` removes it. We don't `reserve()`, because it only ever holds one root-to-leaf path.
- `TreeNode* cur = root;`: the node we're currently exploring from.
- `while (true) {`: keep going until the `return` inside finds the answer. `k` is guaranteed to be valid, so the answer is always found.
- `while (cur) {                             // slide down to the smallest value`: as long as there is a node here, go left.
- `st.push_back(cur);`: remember this node; we'll come back to it after its left side is done.
- `cur = cur->left;`: step into the left child (smaller values).
- `}`: end of the "go left" loop; now `cur` is `nullptr`, and the top of the stack is the smallest value not yet counted.
- `cur = st.back();                          // smallest value not yet counted`: take the top node.
- `st.pop_back();`: remove it from the stack; we're visiting it now.
- `if (--k == 0) return cur->val;            // that was the k-th: stop right away`: `--k` subtracts 1 first, then compares. If it hits 0, this node is the k-th one in sorted order, so return its value immediately.
- `cur = cur->right;                         // next come the values just above it`: after a node come the values in its right subtree. The next loop round goes down-left from there; if there's no right child, `cur` is `nullptr` and we simply pop the next node from the stack.
- `}`: end of the main loop.
- `}`: end of the function. No `return` is needed after `while (true)`, because the loop can only be left through the `return` inside.
- `};`: end of the class; the `;` is required.

## 8. Dry run
Second example, `k = 3`:
```
          5
         / \
        3   6
       / \
      2   4
     /
    1
```

| Step | Action | Stack (bottom → top) | k after | Visited |
|---|---|---|---|---|
| 1 | go left from 5: push 5, 3, 2, 1 | 5, 3, 2, 1 | 3 | |
| 2 | pop 1, count it | 5, 3, 2 | 2 | 1 |
| 3 | 1 has no right child; pop 2 | 5, 3 | 1 | 1, 2 |
| 4 | 2 has no right child; pop 3 | 5 | 0 → **return 3** | 1, 2, 3 |

Answer: `3`. Nodes 4, 5 (as a visit) and 6 were never visited.

## 9. Complexity
- **Brute force:** time O(n log n) (collect n values, then sort); space O(n) for the vector, plus O(h) recursion.
- **Optimized:** time O(h + k): we go down one path (h nodes) and then visit k nodes in order. In the worst case (k = n, or a tree shaped like a line) that's O(n). Space O(h) for the stack: about 14 for a balanced tree of 10,000 nodes, up to 10,000 for a line-shaped tree.
- **Trade-off:** **Morris traversal** can do in-order in O(1) extra space by temporarily rewiring `right` pointers, but it has to finish the walk to undo its changes, so it can't stop early cleanly, and it's slower in practice and hard to read. The stack version is the better pick on LeetCode.

## 10. Tricky parts
- **Counting starts at 1**, not 0: `k = 1` means the smallest value.
- **After popping a node, go to its right child**, not back up. The stack takes care of going back up.
- **The follow-up:** "What if the tree changes often and you're asked for the k-th smallest many times?" Store in each node the size of its left subtree; then you can find the k-th in O(h) by going left or right like a binary search.

## 11. Common mistakes
- Using pre-order (node, left, right) order: values don't come out sorted.
- Counting with a global variable in a recursive solution and forgetting to stop the other recursive calls once found: correct answer, but wasted work.
- Pushing the right child onto the stack right after popping, instead of sliding down-left from it: breaks the sorted order.
- Using `std::stack<TreeNode*>`: it works, but it's backed by a `deque`, which uses more memory than a `vector`.

## 12. Pattern
**BST in-order traversal = sorted order**, done **iteratively with a stack** for early stopping.

Other problems using it: 94. Binary Tree Inorder Traversal, 98. Validate Binary Search Tree (yesterday), 173. Binary Search Tree Iterator (this exact loop, split into `next()` calls), 530. Minimum Absolute Difference in BST, 501. Find Mode in Binary Search Tree, 99. Recover Binary Search Tree.

## 13. Memory trick
**"Slide left, pop, count, step right."**

Picture a playground slide for each left branch. You slide all the way down-left, dropping a marker at every node you pass. At the bottom, you pick up the last marker and count "one". Then you take one step right and slide down-left again. The counting always goes from smallest to biggest, and you stop the second you hit k.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "It's a valid BST, k is 1-based and always valid, and I return the k-th smallest value. Can values repeat?" (In this problem they don't.)
2. **Brute force:** "Collect all values, sort, index `k - 1`. O(n log n) time, O(n) space. It ignores the BST property."
3. **Spot the waste:** "A BST's in-order traversal is already sorted, so I don't need to sort, and I don't need to visit more than k nodes."
4. **The improvement:** "Iterative in-order with a stack: go left pushing nodes, pop one and count, then move to its right child. I stop when the count reaches k. O(h + k) time, O(h) space."
5. **Edge cases:** k = 1 (the leftmost node), k = n (the rightmost node), a tree that's a straight line to the left or right, a single node.
6. **What interviewers look for:** knowing that in-order of a BST is sorted (the key insight), writing the iterative version cleanly, stopping early, and stating space as O(h). Be ready for the follow-up about frequent updates: keep a left-subtree size in each node (an "order-statistic tree"), which makes each query O(h).
