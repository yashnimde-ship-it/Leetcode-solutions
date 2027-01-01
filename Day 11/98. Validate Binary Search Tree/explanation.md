# 98. Validate Binary Search Tree (Medium)

## 1. Problem in simple words
You get the root of a binary tree. Return `true` if it is a valid **binary search tree (BST)**:
- every number in a node's **left** subtree is **smaller** than the node's number,
- every number in its **right** subtree is **larger**,
- and both subtrees are BSTs too.

"Smaller" and "larger" are strict, so equal numbers are not allowed. The tree has 1 to 10,000 nodes, and values go from `INT_MIN` to `INT_MAX` (the full `int` range). This is your first BST problem; a BST is the tree version of a sorted array, the idea behind 704. Binary Search.

## 2. Example
```
    2
   / \        → true
  1   3

    5
   / \
  1   4       → false (4 is 5's right child, but 4 < 5)
     / \
    3   6

    5
   / \
  4   6       → false (3 is below 6, which is fine for 6, but 3 is in 5's right subtree)
     / \
    3   7
```
The third tree is the classic trap: every parent-child pair looks fine on its own, but the rule is about the **whole** subtree.

## 3. Brute force
A first idea: for every node, check that the **largest** number in its left subtree is smaller than it and the **smallest** number in its right subtree is larger, finding those by walking the subtrees each time.

Steps:
- Write `maxOf(node)` and `minOf(node)` that walk a whole subtree.
- For each node: `maxOf(left) < val` and `minOf(right) > val`, then recurse on both children.

```cpp
int maxOf(TreeNode* n) {
    int m = n->val;
    if (n->left)  m = max(m, maxOf(n->left));
    if (n->right) m = max(m, maxOf(n->right));
    return m;
}
int minOf(TreeNode* n) {
    int m = n->val;
    if (n->left)  m = min(m, minOf(n->left));
    if (n->right) m = min(m, minOf(n->right));
    return m;
}
bool isValidBST(TreeNode* root) {
    if (!root) return true;
    if (root->left && maxOf(root->left) >= root->val) return false;
    if (root->right && minOf(root->right) <= root->val) return false;
    return isValidBST(root->left) && isValidBST(root->right);
}
```
- `int maxOf(TreeNode* n) {`: returns the biggest number anywhere under `n` (called only on real nodes).
- `int m = n->val;`: start with this node's number.
- `if (n->left)  m = max(m, maxOf(n->left));`: if there's a left child, include the biggest number on the left.
- `if (n->right) m = max(m, maxOf(n->right));`: same on the right.
- `return m;`: the biggest number found.
- `}`: end.
- `int minOf(TreeNode* n) {` … `}`: the same, with `min` for the smallest number.
- `bool isValidBST(TreeNode* root) {`: the main check.
- `if (!root) return true;`: an empty tree is a valid BST.
- `if (root->left && maxOf(root->left) >= root->val) return false;`: something on the left is too big.
- `if (root->right && minOf(root->right) <= root->val) return false;`: something on the right is too small.
- `return isValidBST(root->left) && isValidBST(root->right);`: both subtrees must also be valid.
- `}`: end.

**Why it's slow:** `maxOf` and `minOf` walk entire subtrees, and that's repeated at every node. On a long chain of 10,000 nodes, that's about 50 million steps: O(n²).

Analogy: to check that a school's classes are lined up by height, the inspector re-measures every student in the back half each time they look at a new student, instead of just telling each student "you must be between this height and that height".

## 4. Optimized logic: pass down an allowed window (lower and upper bound)
Each node has a **window** of numbers it is allowed to hold. The root can be anything. When you go **left** from a node with value `v`, everything down there must be **less than `v`**, so the upper bound becomes `v`. When you go **right**, everything must be **greater than `v`**, so the lower bound becomes `v`. The other bound is inherited from above, and that inherited bound is exactly what catches the trap in the third example.

Steps:
- Write `valid(node, lo, hi)`: every value in this subtree must be strictly between `lo` and `hi`.
- If `node` is `nullptr`, return `true`.
- If `node->val <= lo` or `node->val >= hi`, return `false`.
- Return `valid(node->left, lo, node->val) && valid(node->right, node->val, hi)`.
- Start with `valid(root, LLONG_MIN, LLONG_MAX)`.

Why `long long` bounds: node values can be `INT_MIN` or `INT_MAX` themselves. If the starting bounds were `INT_MIN`/`INT_MAX`, a node holding `INT_MAX` would fail `val >= hi` even though it's valid. A `long long` range is wider than any `int`, so the starting window really means "anything goes".

Why this helps:
- **Runtime:** every node is checked once, O(n), and `&&` stops at the first broken node.
- **Memory:** no arrays; just two numbers per recursive call on the stack, O(h).

Analogy: a building with floors numbered in order. The manager tells the person going left "only rooms below 5 from here on", and the next person going right "only rooms above 3, but still below 5". Each person carries a note with both limits.

## 5. Key concepts
- **Binary search tree:** left subtree all smaller, right subtree all larger, at every node. Why it matters: it lets you search like binary search, halving the options at each step. Analogy: a phone book where everything before a page is earlier in the alphabet and everything after is later.
- **Global rule, not just parent-child:** a node must respect **all** its ancestors, not only its parent. Why it matters: checking only `left->val < val < right->val` misses the third example. Analogy: a junior employee must follow the company's rules, not only their direct manager's.
- **Passing bounds down (top-down recursion):** each call receives the window from its parent and narrows it. Why it helps: the check at each node is O(1) instead of scanning a subtree. Analogy: a relay race baton with instructions written on it.
- **`long long` and `LLONG_MIN`/`LLONG_MAX`:** a 64-bit integer type and its smallest and largest values. Why it helps: the starting window is wider than any possible `int`, so edge values like `INT_MAX` aren't wrongly rejected. Analogy: using a bigger ruler when the object is exactly as long as the small one.
- **In-order traversal gives sorted order:** visiting left, node, right in a BST gives the values in increasing order. Why it matters: it's an equally good second solution (check each value is bigger than the previous). Analogy: reading a sorted bookshelf left to right.

## 6. Code
```cpp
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
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects. The helper before `public:` is private.
- `// Every value in this subtree must be strictly between lo and hi.`: what the helper checks.
- `bool valid(TreeNode* node, long long lo, long long hi) {`: takes a node and the two (exclusive) limits, as 64-bit numbers.
- `if (!node) return true;                              // empty subtree is fine`: nothing here can break the rule.
- `if (node->val <= lo || node->val >= hi) return false; // outside the allowed window`: the value must be strictly greater than `lo` and strictly less than `hi`. The `int` value is automatically widened to `long long` for the comparison.
- `return valid(node->left, lo, node->val)              // left side: below this value`: going left, the upper limit becomes this node's value; the lower limit stays.
- `&& valid(node->right, node->val, hi);            // right side: above this value`: going right, the lower limit becomes this node's value; the upper limit stays. `&&` skips the right side if the left side already failed.
- `}`: end of the helper.
- `public:`: the part LeetCode can call.
- `bool isValidBST(TreeNode* root) {`: the function LeetCode calls.
- `return valid(root, LLONG_MIN, LLONG_MAX);            // long long so INT_MIN/INT_MAX values still fit inside`: start with a window wider than every `int`, so the root can hold any value.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`root = [5, 4, 6, null, null, 3, 7]`)
| Call | node | lo | hi | check | result |
|---|---|---|---|---|---|
| valid(5) | 5 | -∞ | +∞ | ok | go left |
| valid(4) | 4 | -∞ | 5 | ok; children null → `true` | `true` |
| back at 5 | | | | go right | |
| valid(6) | 6 | 5 | +∞ | ok | go left |
| valid(3) | 3 | **5** | 6 | 3 <= 5 → broken | `false` |
| back at 6, then 5 | | | | `false`, the 7 is never checked | `false` |

Answer: `false`. The lower bound 5 was inherited from the root, which is exactly what a parent-child-only check misses.

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (subtree max/min at every node) | O(n²) worst | O(h) | rescans subtrees |
| In-order into a vector, then check sorted | O(n) | O(n) | stores every value |
| Bounds recursion (ours) | O(n) | O(h) | each node once, two numbers per level |

An in-order walk that only remembers the previous value is also O(n) time and O(h) space, just as good. The bounds version is chosen here because it needs no "previous node" member variable and it stops as soon as a node is out of range.

## 10. Tricky parts
- **Whole subtree, not just children:** the third example.
- **Strict inequality:** duplicates make it invalid (`[1, 1]` is `false`), so use `<=` and `>=` in the failure check.
- **Values at the `int` limits:** a single node `[2147483647]` must be `true`. `int` bounds would break this; `long long` bounds don't.

## 11. Common mistakes
- Only checking `node->left->val < node->val < node->right->val`.
- Using `INT_MIN` / `INT_MAX` as the starting bounds.
- Using `<` / `>` in the failure check, which wrongly allows duplicates.
- Swapping the bounds when recursing (passing `node->val` as the lower bound on the left side).
- Storing the whole in-order list when only the previous value is needed (works, but wastes memory).

## 12. Pattern
**Top-down DFS passing constraints (a valid range) to children.** And the BST fact: in-order traversal = sorted order.

Other problems that use it:
- 230. Kth Smallest Element in a BST (in-order)
- 235. Lowest Common Ancestor of a BST (use the ordering to pick a side)
- 700. Search in a Binary Search Tree
- 450. Delete Node in a BST
- 1008. Construct BST from Preorder Traversal (same window idea)
- 530. Minimum Absolute Difference in BST (in-order with a previous value)

## 13. Memory trick
**"Go left, lower the ceiling. Go right, raise the floor."**

Picture each node standing in a room with a floor and a ceiling. Whenever you walk through the left door, the ceiling drops down to the current node's number; through the right door, the floor rises up to it. The walls you inherited never go away. If anyone doesn't fit between their floor and ceiling, the tree is not a BST.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Every node's entire left subtree must be smaller and entire right subtree larger, strictly. Are duplicates allowed?" (No.) "Values can be the full int range?" (Yes.)
2. **Brute force first:** "For each node, compute the max of the left subtree and the min of the right subtree. That rescans subtrees: O(n²) on a skewed tree."
3. **Spot the waste:** "Instead of asking the subtree what it contains, I can tell it what it's allowed to contain."
4. **The improvement:** "Pass down a (low, high) window; going left sets high to the node's value, going right sets low. O(n) time, O(h) space." Mention the alternative: "Or an in-order traversal, checking each value is bigger than the previous."
5. **Edge cases:** single node, duplicates, `INT_MIN`/`INT_MAX` values (hence `long long` bounds, or `nullptr`/`optional` bounds), the grandparent trap.
6. **Follow-up:** "Very deep trees could overflow the stack; an iterative in-order traversal with an explicit stack avoids that."
7. **What interviewers look for:** catching the grandparent trap, handling the int-limit edge case without hacks, and knowing that in-order traversal of a BST is sorted.
