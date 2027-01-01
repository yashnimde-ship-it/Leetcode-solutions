# 101. Symmetric Tree (Easy)

## 1. Problem in simple words
You get the root of a binary tree. Return `true` if the tree is a mirror image of itself around its centre line: fold it down the middle and the left half lands exactly on the right half. Otherwise return `false`.

The tree has 1 to 1000 nodes. This is the close cousin of yesterday's 100. Same Tree: instead of comparing two trees side by side, you compare the left half with the **mirror** of the right half.

## 2. Example
```
     1                      1
    / \                    / \
   2   2     → true       2   2     → false
  / \ / \                  \   \
 3  4 4  3                  3   3
```
In the first tree, the outer pair (3 and 3) match and the inner pair (4 and 4) match. In the second, the left 2 has its child on the right, and the right 2 also has its child on the right, so the halves are not mirrors.

## 3. Brute force
A first idea: build a flipped copy of the right half, then check whether it equals the left half with the Same Tree check.

Steps:
- Copy the right subtree while swapping every node's left and right children (like 226. Invert Binary Tree, but on a copy).
- Compare the left subtree with that flipped copy, node by node.
- Return the result.

```cpp
TreeNode* flipCopy(TreeNode* node) {
    if (!node) return nullptr;
    return new TreeNode(node->val, flipCopy(node->right), flipCopy(node->left));
}
bool same(TreeNode* a, TreeNode* b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}
bool isSymmetric(TreeNode* root) {
    return same(root->left, flipCopy(root->right));
}
```
- `TreeNode* flipCopy(TreeNode* node) {`: a helper that returns a new, mirrored copy of the tree under `node`.
- `if (!node) return nullptr;`: an empty spot copies to an empty spot.
- `return new TreeNode(node->val, flipCopy(node->right), flipCopy(node->left));`: make a new node with the same number, but put the flipped **right** side on the left and the flipped **left** side on the right. `new` allocates memory for the node.
- `}`: end of the helper.
- `bool same(TreeNode* a, TreeNode* b) {`: the Same Tree check from problem 100.
- `if (!a || !b) return a == b;`: if at least one is empty, they match only when both are empty.
- `return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);`: numbers equal, left sides equal, right sides equal.
- `}`: end of the helper.
- `bool isSymmetric(TreeNode* root) {`: the main function.
- `return same(root->left, flipCopy(root->right));`: compare the left half with the mirrored right half.
- `}`: end of the function.

**Why it's wasteful:** it builds a whole second copy of half the tree (up to about 500 new nodes) that is thrown away afterwards, and it never frees that memory. It also always copies the entire right half even if the very first pair of nodes already differ.

Analogy: to check whether your face is symmetric, you print a photo of the right half, flip the print over, and hold it against the left half. It works, but you wasted paper when you could have just looked in a mirror.

## 4. Optimized logic: walk both halves at once, in mirrored directions
Two subtrees `a` and `b` are mirrors of each other if:
- both are empty, **or**
- both exist, their numbers are equal, `a`'s **left** mirrors `b`'s **right** (the outer pair), and `a`'s **right** mirrors `b`'s **left** (the inner pair).

The whole tree is symmetric if `root->left` and `root->right` are mirrors.

Steps:
- Write a helper `mirror(a, b)`.
- If either is `nullptr`, return `a == b` (true only if both are empty).
- Otherwise return `a->val == b->val && mirror(a->left, b->right) && mirror(a->right, b->left)`.
- Call `mirror(root->left, root->right)`.

Why this helps:
- **Runtime:** each node is looked at once at most, and `&&` stops at the first mismatch, so a non-symmetric tree is often rejected after a few steps.
- **Memory:** no copied nodes at all. The only extra memory is the recursion call stack, one small frame per level, O(h).

Analogy: two people stand at the top of the tree, one on each side. Whenever one steps to the **outside**, the other also steps to the outside; when one steps inward, so does the other. At every spot they call out their numbers. The first time the numbers differ, they stop.

## 5. Key concepts
- **Mirror pairing:** in a mirror, left becomes right. So the partner of `a->left` is `b->right`, and the partner of `a->right` is `b->left`. Why it helps: it turns "is the tree symmetric?" into a Same-Tree-style check with the directions crossed. Analogy: when you raise your right hand, your reflection raises its left.
- **Helper with two pointers:** the question is about pairs of nodes, not single nodes, so the helper takes two. Why it helps: the main function's signature takes one root, but the real work needs two positions at once. Analogy: checking a pair of shoes, not one shoe.
- **One-line null base case:** `if (!a || !b) return a == b;` covers both empty (`true`) and one empty (`false`). Why it helps: short, and we never read `->val` from a `nullptr`. Analogy: two empty hands match; one empty and one holding something don't.
- **Short-circuit `&&`:** C++ evaluates left to right and stops at the first `false`. Why it helps: a mismatch near the top skips the rest of the tree. Analogy: a teacher who stops marking a test once it's clear it fails.
- **Private helper in the class:** `mirror` is written above `public:`, so it's private by default. Why it helps: LeetCode only calls `isSymmetric`; the helper is an internal detail. Analogy: the kitchen of a restaurant, which guests don't walk into.

## 6. Code
```cpp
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
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects your answer in. Members listed before `public:` are private.
- `// Are these two subtrees mirror images of each other?`: a comment saying what the helper answers.
- `bool mirror(TreeNode* a, TreeNode* b) {`: a private helper taking pointers to two subtrees, returning `true` if they are mirrors.
- `if (!a || !b) return a == b;            // both empty: mirror; only one empty: not`: `!a` is true when `a` is `nullptr`. If at least one side is empty, they mirror only when both are empty, which is exactly `a == b` (two `nullptr`s are equal).
- `return a->val == b->val                 // same number here,`: both nodes exist now, so reading `->val` is safe. First their numbers must match.
- `&& mirror(a->left, b->right)        // outer pair matches,`: then `a`'s left must mirror `b`'s right, the two outside branches.
- `&& mirror(a->right, b->left);       // and inner pair matches`: then the two inside branches. These three lines are one `return` statement; the `;` ends it.
- `}`: end of the helper.
- `public:`: everything below can be called from outside the class (LeetCode's tester calls it).
- `bool isSymmetric(TreeNode* root) {`: the function LeetCode calls with the root.
- `return mirror(root->left, root->right); // a tree is symmetric if its two halves mirror`: the root itself always matches itself, so only its two halves need checking. The tree has at least one node, so `root` is never `nullptr` here.
- `}`: end of the function.
- `};`: end of the class. C++ requires the semicolon after a class.

## 8. Dry run (`root = [1, 2, 2, 3, 4, 4, 3]`)
| Call | a | b | What happens | Returns |
|---|---|---|---|---|
| mirror(2L, 2R) | 2 | 2 | values equal, check outer pair | waits |
| mirror(3, 3) | 3 | 3 | values equal; children (null,null) twice → `true` | `true` |
| back in (2L, 2R) | | | outer ok, check inner pair | waits |
| mirror(4, 4) | 4 | 4 | values equal; children all null → `true` | `true` |
| back in (2L, 2R) | | | `true && true && true` | `true` |

Answer: `true`.

For `[1, 2, 2, null, 3, null, 3]`: mirror(2L, 2R) → values equal → the outer pair is mirror(left 2's left, right 2's right) = mirror(null, 3). Only one side is empty, so it returns `false`, and the inner pair is never checked. Answer: `false`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (flipped copy + Same Tree) | O(n) | O(n) | builds a copy of half the tree |
| Mirror recursion (ours) | O(n) | O(h) | each node visited once, only the call stack |

`n` = number of nodes, `h` = height (at most 1000 for a fully skewed tree, about 10 for a balanced one). An iterative version with a queue of node pairs is also O(n), but the queue lives on the heap and can hold up to n/2 pairs, so recursion uses less memory for typical trees.

## 10. Tricky parts
- **Cross the directions.** The partners are (left, right) and (right, left), not (left, left).
- **Values alone aren't enough.** `[1,2,2,null,3,null,3]` has matching values level by level, but the shape isn't mirrored, so the null checks matter.
- **Check `nullptr` before reading `->val`.**
- **A single node is symmetric** (both halves are empty).

## 11. Common mistakes
- Calling `mirror(a->left, b->left)`: that checks "same", not "mirror".
- Comparing each level's values as a list without the empty spots: different shapes can give the same list.
- Calling `isSymmetric` recursively on `root->left` and `root->right` separately: that asks whether each half is symmetric by itself, which is a different question.
- Forgetting the `;` after `};` of the class.

## 12. Pattern
**Tree recursion on two trees at once (walk two pointers in step).** Here the two pointers walk in mirrored directions.

Other problems that use it:
- 100. Same Tree (same walk, directions not crossed)
- 226. Invert Binary Tree (produces the mirror instead of checking it)
- 572. Subtree of Another Tree
- 617. Merge Two Binary Trees
- 951. Flip Equivalent Binary Trees (allows either pairing at each node)

## 13. Memory trick
**"Outside with outside, inside with inside."**

Picture two dancers facing each other across the trunk of the tree. When one swings an arm outward, the other swings the opposite arm outward too, like a reflection. If at any moment their moves don't match, the dance is over.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Symmetric means the left subtree is a mirror image of the right subtree, in shape and in values. Can the tree be a single node?" (Yes, and that's symmetric.)
2. **Brute force first:** "I could make an inverted copy of the right subtree and compare it to the left with the Same Tree check. That's O(n) time but O(n) extra memory for the copy."
3. **Spot the waste:** "I don't need a copy. I can walk both halves together, just stepping in opposite directions."
4. **The improvement:** "A helper `mirror(a, b)`: if either is null return whether both are; otherwise values must match, `a.left` must mirror `b.right`, and `a.right` must mirror `b.left`. O(n) time, O(h) stack space."
5. **Edge cases:** single node, one side empty, equal values but mirrored shape broken, a very deep skewed tree.
6. **Follow-up they often ask:** "Can you do it iteratively?" Yes: push `(root.left, root.right)` into a queue, pop pairs, and push `(a.left, b.right)` and `(a.right, b.left)`.
7. **What interviewers look for:** a clean null base case, getting the crossed pairing right on the first try, and connecting it to Same Tree ("it's Same Tree with the directions crossed").
