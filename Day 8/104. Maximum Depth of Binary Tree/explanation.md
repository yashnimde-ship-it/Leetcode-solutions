# 104. Maximum Depth of Binary Tree (Easy)

## 1. Problem in simple words
A **binary tree** is a set of boxes (nodes) where each box holds a number and can point to at most two child boxes: a left one and a right one. The top box is the **root**. The **depth** is the number of boxes on the longest path going down from the root to a box with no children (a leaf). Return that depth. An empty tree has depth 0. The tree has up to 10,000 nodes.

This is your first tree problem. LeetCode gives you this struct (CI's `prelude.h` has it too):
```cpp
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
};
```

## 2. Example
```
    3
   / \
  9  20
    /  \
   15   7
```
- `root = [3, 9, 20, null, null, 15, 7]` → `3` (path 3 → 20 → 15 has 3 boxes)
- `root = [1, null, 2]` → `2` (1 → 2)
- `root = []` → `0`

## 3. Brute force
A "brute force" here is to list every path from the root to every leaf, measure each path, and keep the longest. You walk the tree carrying the current path in a vector.

Steps:
- Start at the root with an empty path.
- Add the current node to the path.
- If it's a leaf, record the path's length.
- Otherwise go left, then go right, then remove the node from the path.

```cpp
int best = 0;
vector<TreeNode*> path;
void walk(TreeNode* node) {
    if (!node) return;
    path.push_back(node);
    if (!node->left && !node->right) best = max(best, (int)path.size());
    walk(node->left);
    walk(node->right);
    path.pop_back();
}
```
- `int best = 0;`: longest path found so far.
- `vector<TreeNode*> path;`: the boxes on the way from the root to where we are now.
- `void walk(TreeNode* node) {`: a function that visits a node and everything below it.
- `if (!node) return;`: no box here (an empty child), so nothing to do.
- `path.push_back(node);`: step onto this box.
- `if (!node->left && !node->right) best = max(best, (int)path.size());`: a leaf; measure this path and keep the biggest.
- `walk(node->left);`: explore everything on the left.
- `walk(node->right);`: then everything on the right.
- `path.pop_back();`: step back up, so the path is right for the next branch.
- `}`: end of the function.

**Why it's wasteful:** it still runs in O(n) time, but it stores the whole path, uses member variables and does extra bookkeeping. We don't need the path at all, only its length.

Analogy: to find the deepest floor in a building with many staircases, you write down every floor you pass on a notepad, then count the lines on the notepad at each dead end. You only needed to count.

## 4. Optimized logic: recursion ("ask your children")
Every node can answer one question: "how deep is the tree below me, including me?" Its answer is:
- `0` if the node doesn't exist.
- Otherwise `1 + the bigger of (left child's answer, right child's answer)`.

The root's answer is the depth of the whole tree.

Steps:
- If `root` is `nullptr`, return 0.
- Ask the left subtree for its depth.
- Ask the right subtree for its depth.
- Return `1 + max(left, right)`.

Why this helps:
- **Runtime:** every node is visited exactly once, O(n). Each visit is a comparison and an add.
- **Memory:** no path vector and no queue. The only memory is the call stack, one small frame per level of the tree: O(h), where `h` is the height. For a balanced tree that's about `log n` (around 14 levels for 10,000 nodes). For a tree shaped like a straight line it's `n`, but 10,000 frames is still safe.
- **BFS alternative:** walking level by level with a `queue` also works in O(n), but the queue can hold a whole level (up to about `n / 2` nodes) and it allocates on the heap. Recursion is shorter and usually scores better on LeetCode's memory chart for this problem.

Analogy: a company boss wants to know how many levels of management there are. Instead of drawing the whole chart, she asks each of her two managers "how many levels are under you, counting you?". They ask their reports the same thing. Each person answers "1 plus the bigger answer I got". The answer bubbles up to the boss.

## 5. Key concepts
- **Binary tree:** nodes with up to two children. Why it matters: lots of interview problems are trees, and almost all of them are solved by asking the children. Analogy: a family tree where each person has at most two kids.
- **Pointers and `nullptr`:** `TreeNode*` is the address of a node. `nullptr` means "no node here". `root->left` follows the arrow to the left child. Why it matters: an empty child is `nullptr`, and that's our stopping point. Analogy: a signboard that either points to a house or says "nothing this way".
- **Recursion:** a function that calls itself on a smaller piece of the problem. It needs a **base case** (when to stop: `nullptr` returns 0) and a **recursive case** (`1 + max(...)`). Why it helps: the code matches the shape of the tree. Analogy: Russian dolls; open each one until you reach the smallest, which has nothing inside.
- **Call stack:** each call waits for its children to finish; the waiting calls form a stack in memory. Why it matters: that's the O(h) space. Analogy: a pile of plates; you can only finish the top one.
- **DFS (depth-first search):** go as deep as possible down one branch before trying the next. Our recursion is a DFS.
- **`!root`:** short for `root == nullptr`. A pointer counts as "false" when it's null.
- **`max(a, b)`:** gives the bigger of two values, from `<algorithm>`.

## 6. Code
```cpp
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;  // an empty tree has depth 0
        return 1 + max(maxDepth(root->left), maxDepth(root->right));  // me + my deeper side
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable from outside.
- `int maxDepth(TreeNode* root) {`: takes a pointer to the root box and returns the depth. If the tree is empty, `root` is `nullptr`.
- `if (!root) return 0;  // an empty tree has depth 0`: base case. No box means zero levels. This also stops the recursion at the bottom of every branch.
- `return 1 + max(maxDepth(root->left), maxDepth(root->right));  // me + my deeper side`: ask the left side and the right side how deep they are, take the bigger one, and add 1 for the current box.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`root = [3, 9, 20, null, null, 15, 7]`)
The calls go down first, then the answers come back up.

| Call | Left answer | Right answer | Returns |
|---|---|---|---|
| maxDepth(9) | maxDepth(null) = 0 | maxDepth(null) = 0 | 1 + max(0, 0) = 1 |
| maxDepth(15) | 0 | 0 | 1 |
| maxDepth(7) | 0 | 0 | 1 |
| maxDepth(20) | 1 (from 15) | 1 (from 7) | 1 + max(1, 1) = 2 |
| maxDepth(3) | 1 (from 9) | 2 (from 20) | 1 + max(1, 2) = 3 |

Call stack at its tallest, while visiting 15: `maxDepth(3) → maxDepth(20) → maxDepth(15)`, three frames. That's the height.

Answer: `3`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (store every path) | O(n) | O(h) path + O(h) stack | visits each node once, keeps a path vector |
| BFS level by level (queue) | O(n) | O(w), up to O(n) | the queue holds a whole level |
| Recursive DFS (ours) | O(n) | O(h) | one call frame per level |

`h` is the tree's height (from about `log n` to `n`), `w` the widest level. Trade-off: recursion's memory grows with the height and BFS's with the width. For LeetCode's trees, the recursive version is the shortest and usually the lighter one. On a tree with millions of nodes in a straight line, recursion could overflow the stack, and BFS or an explicit stack would be safer.

## 10. Tricky parts
- **Empty tree:** `root` can be `nullptr`. Check it before using `root->left`, or the program crashes.
- **Depth counts nodes, not edges.** A single node has depth 1, not 0.
- **Don't call `maxDepth` twice per side** (for example once to compare and once to return). That turns O(n) into much more work.
- **A node with only one child:** the empty side returns 0, so `max` picks the real side. No special case is needed.

## 11. Common mistakes
- Forgetting the base case, so the code follows a `nullptr` and crashes.
- Returning `max(left, right)` without the `+ 1`.
- Counting edges (depth of a single node = 0) instead of nodes.
- Using `min` thinking of the shortest path (that's 111. Minimum Depth, which also needs care with one-child nodes).

## 12. Pattern
**Tree recursion / DFS: "solve it for the children, then combine."** This is the most important tree pattern. You'll use it again and again.

Other problems that use it:
- 226. Invert Binary Tree
- 100. Same Tree
- 101. Symmetric Tree
- 111. Minimum Depth of Binary Tree
- 110. Balanced Binary Tree
- 543. Diameter of Binary Tree (Medium-ish, same idea with one extra variable)

## 13. Memory trick
**"Ask both kids, take the taller, add yourself."**

Picture a family photo where everyone stands on the shoulders of their parent. To know how tall the tower is, each person asks their two kids "how tall is the tower on you?", takes the taller answer and adds their own height of one. Empty shoulders say "zero".

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Depth means the number of nodes on the longest root-to-leaf path. An empty tree is 0, a single node is 1, right?" Confirming nodes-vs-edges early avoids an off-by-one.
2. **Brute force first:** "I could record every root-to-leaf path and take the longest. That works but stores paths I don't need."
3. **Spot the waste:** "I only need lengths, and each subtree's length can be computed from its children."
4. **The improvement:** "Recursively: null returns 0, otherwise 1 plus the max of the two children. O(n) time, O(h) space for the call stack."
5. **Mention the alternative:** "I could also do BFS with a queue and count levels. That avoids deep recursion on a very skewed tree but uses O(width) memory." Interviewers like hearing both.
6. **Edge cases:** empty tree, single node, a tree that's a straight line (worst case for stack depth).
7. **What interviewers look for:** a clean base case, correct `+1`, and that you can state the space as O(h) and explain why (the call stack). Many candidates say O(1) space here, which is wrong.
