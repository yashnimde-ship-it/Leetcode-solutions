# 100. Same Tree (Easy)

## 1. Problem in simple words
You get the roots of two binary trees, `p` and `q`. Return `true` if the two trees are exactly the same: same shape **and** the same number in every matching spot. Otherwise return `false`.

Each tree has up to 100 nodes, and either can be empty. It's the third tree problem after 104. Maximum Depth and 226. Invert Binary Tree, and it uses the same "ask your children" recursion.

## 2. Example
```
p:   1        q:   1        → true
    / \           / \
   2   3         2   3

p:   1        q:   1        → false (2 is on the left in p, on the right in q)
    /               \
   2                 2

p:   1        q:   1        → false (same shape, different numbers)
    / \           / \
   2   1         1   2
```

## 3. Brute force
A first idea: write each tree out as a list (including markers for empty spots), then compare the two lists.

Steps:
- Walk tree `p` in pre-order and write every value, writing `#` for each missing child.
- Do the same for `q`.
- Return whether the two lists are equal.

```cpp
void write(TreeNode* node, vector<int>& out) {
    if (!node) { out.push_back(INT_MIN); return; }
    out.push_back(node->val);
    write(node->left, out);
    write(node->right, out);
}
bool isSameTree(TreeNode* p, TreeNode* q) {
    vector<int> a, b;
    write(p, a);
    write(q, b);
    return a == b;
}
```
- `void write(TreeNode* node, vector<int>& out) {`: a helper that appends the tree under `node` to `out`.
- `if (!node) { out.push_back(INT_MIN); return; }`: an empty spot is written as a special marker (`INT_MIN`, a number no node uses here), so shapes are recorded too.
- `out.push_back(node->val);`: write this node's number.
- `write(node->left, out);`: then the left side.
- `write(node->right, out);`: then the right side.
- `}`: end of the helper.
- `bool isSameTree(TreeNode* p, TreeNode* q) {`: the main function.
- `vector<int> a, b;`: two lists, one per tree.
- `write(p, a);`: fill `a` from `p`.
- `write(q, b);`: fill `b` from `q`.
- `return a == b;`: `==` on vectors compares length and every element.
- `}`: end of the function.

**Why it's wasteful:** it always walks **both whole trees** and stores about 2n numbers, even if the very first nodes already differ.

Analogy: to check whether two Lego models are identical, you take both apart completely, write every brick on paper, and only then compare the papers, even if the top brick was already a different colour.

## 4. Optimized logic: compare node by node, stop at the first difference
Two trees are the same if:
- both are empty, **or**
- both exist, their root numbers are equal, their left subtrees are the same, and their right subtrees are the same.

Steps:
- If either `p` or `q` is `nullptr`: they're the same only if **both** are `nullptr`, so return `p == q`.
- Otherwise return `p->val == q->val && isSameTree(p->left, q->left) && isSameTree(p->right, q->right)`.

Why this helps:
- **Runtime:** `&&` stops at the first `false` (this is called short-circuiting). So the moment one pair of nodes differs, the whole check stops. Worst case (the trees are equal) is still O(n), but we never do more than one visit per node.
- **Memory:** no lists. The only extra memory is the call stack, one small frame per level: O(h), with `h` at most 100 here.

Analogy: two friends each hold one model and compare them together brick by brick, starting from the top. As soon as one says "mine is red here, yours is blue", they stop.

## 5. Key concepts
- **Binary tree recursion:** a tree is a root plus a left tree plus a right tree, so "are these trees equal?" becomes "are the roots equal, and are the left trees equal, and are the right trees equal?". Analogy: checking two family trees generation by generation.
- **Base case with two pointers:** `if (!p || !q) return p == q;` handles all three empty cases in one line: both empty → `true`; one empty → `false`. Why it helps: no separate `if`s, and we never read `->val` from a `nullptr`. Analogy: two empty plates match; one empty and one full don't.
- **Short-circuit `&&`:** C++ checks the left side first and skips the rest if it's `false`. Why it helps: an early mismatch skips all the remaining recursion. Analogy: a bouncer who stops checking your other ID once your name isn't on the list.
- **Comparing pointers with `==`:** `p == q` compares addresses. Here it is only reached when at least one is `nullptr`, so it means "are both `nullptr`?". Analogy: "do you both have no ticket?"
- **Call stack space O(h):** each recursive call waits for its children, so the deepest chain of waiting calls equals the tree's height. Analogy: a stack of plates as tall as the tree is deep.

## 6. Code
```cpp
class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        if (!p || !q) return p == q;           // both empty: same; only one empty: different
        return p->val == q->val                // same number here,
            && isSameTree(p->left, q->left)    // same left side,
            && isSameTree(p->right, q->right); // and same right side
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects your answer in.
- `public:`: everything below can be called from outside the class (LeetCode's tester calls it).
- `bool isSameTree(TreeNode* p, TreeNode* q) {`: takes pointers to the two roots and returns `true` or `false`.
- `if (!p || !q) return p == q;           // both empty: same; only one empty: different`: `!p` is true when `p` is `nullptr`. If at least one is empty, the trees match only when both are empty, which is exactly `p == q`.
- `return p->val == q->val                // same number here,`: both nodes exist now, so it's safe to read `->val`. First compare their numbers.
- `&& isSameTree(p->left, q->left)    // same left side,`: only if the numbers match, compare the two left subtrees.
- `&& isSameTree(p->right, q->right); // and same right side`: only if the left sides match too, compare the right subtrees. These three lines are one `return` statement split for readability; the `;` ends it.
- `}`: end of the function.
- `};`: end of the class. The semicolon is required after a class in C++.

## 8. Dry run (`p = [1, 2, 1]`, `q = [1, 1, 2]`)
| Call | p | q | What happens | Returns |
|---|---|---|---|---|
| isSameTree(1, 1) | 1 | 1 | values equal, check left sides | waits |
| isSameTree(2, 1) | 2 | 1 | values differ | `false` |
| back in (1, 1) | | | `true && false` = `false`, right side is **skipped** | `false` |

Answer: `false`. Only 2 calls were made.

For `p = q = [1, 2, 3]`: (1,1) → (2,2) → (null,null) `true`, (null,null) `true` → (3,3) → `true`, `true` → overall `true`. Every node is visited once.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (write both trees out, compare lists) | O(n + m) always | O(n + m) | builds two full lists |
| Recursive compare (ours) | O(min(n, m)) | O(h) | stops at the first difference, only the call stack |

`n`, `m` = node counts, `h` = height of the shorter matching part (at most 100 here). An iterative version with a queue of node pairs also works in O(n), but it uses a heap-allocated queue, so recursion is lighter here.

## 10. Tricky parts
- **Check for `nullptr` before reading `->val`.** Reading `p->val` when `p` is `nullptr` crashes.
- **Same values, different shape** (`[1,2]` vs `[1,null,2]`) must be `false`. Comparing only values in order (without the empty markers) would wrongly say `true`.
- **Both trees empty** is `true`.

## 11. Common mistakes
- Writing `if (!p && !q) return true; if (!p || !q) return false;`: correct but longer; `return p == q` does both.
- Using `||` instead of `&&` between the three checks.
- Comparing `p == q` for real nodes: that compares addresses, not values, and two separate trees never share addresses.
- Writing the trees out with an in-order walk and no empty markers: different shapes can give the same list.

## 12. Pattern
**Tree recursion on two trees at once (walk them in step).**

Other problems that use it:
- 101. Symmetric Tree (compare a tree's left side with the mirror of its right side)
- 572. Subtree of Another Tree (calls Same Tree at every node)
- 617. Merge Two Binary Trees
- 951. Flip Equivalent Binary Trees
- 226. Invert Binary Tree and 104. Maximum Depth (one tree, same recursion shape)

## 13. Memory trick
**"Both empty, both match. Else value, left, right."**

Picture two people walking down two identical-looking staircases holding hands. At every landing they shout out the number on the wall. If the numbers or the stairs ever differ, they let go and stop. If both reach the bottom together, the staircases are twins.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Two trees are the same if they have the same shape and the same value in every position. Can either tree be empty?" (Yes.)
2. **Brute force first:** "I could serialize both trees, including null markers, and compare the strings. That's O(n) time but O(n) extra space, and it always processes both trees fully."
3. **Spot the waste:** "I don't need the full lists. I can compare the trees directly while walking them together, and stop at the first difference."
4. **The improvement:** "Recursively: if either is null, return whether both are null. Otherwise the values must match and both subtrees must match. O(n) time, O(h) space for the call stack."
5. **Edge cases:** both empty, one empty, same values but different shape, a long skewed tree (deep recursion).
6. **Mention the alternative:** "If the tree could be very deep, I'd use an explicit stack or queue of node pairs to avoid a stack overflow."
7. **What interviewers look for:** a clean null-handling base case, never dereferencing null, using `&&` so it stops early, and knowing this function is the building block for 572. Subtree of Another Tree.
