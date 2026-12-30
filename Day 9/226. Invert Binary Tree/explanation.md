# 226. Invert Binary Tree (Easy)

## 1. Problem in simple words
You get the root of a binary tree. "Invert" it means turn it into its mirror image: at every node, the left child and the right child swap places. Return the root of the flipped tree. The tree has up to 100 nodes, and it can be empty.

It's the follow-up to yesterday's 104. Maximum Depth: same `TreeNode` struct, same "ask your children" recursion.

## 2. Example
```
Before:          After:
     4                4
   /   \            /   \
  2     7          7     2
 / \   / \        / \   / \
1   3 6   9      9   6 3   1
```
- `root = [4, 2, 7, 1, 3, 6, 9]` → `[4, 7, 2, 9, 6, 3, 1]`
- `root = [2, 1, 3]` → `[2, 3, 1]`
- `root = []` → `[]`

## 3. Brute force
A first idea many beginners have: build a brand-new mirrored tree. For every node, make a new node with the same value, and set its left to the mirror of the old right and its right to the mirror of the old left.

Steps:
- If the node is empty, the mirror is empty.
- Make a new node with the same value.
- Its left = mirror of the old right subtree.
- Its right = mirror of the old left subtree.
- Return the new node.

```cpp
TreeNode* mirror(TreeNode* node) {
    if (!node) return nullptr;
    TreeNode* copy = new TreeNode(node->val);
    copy->left = mirror(node->right);
    copy->right = mirror(node->left);
    return copy;
}
```
- `TreeNode* mirror(TreeNode* node) {`: a function that returns the mirror of the tree under `node`.
- `if (!node) return nullptr;`: no box here, so the mirror has no box either.
- `TreeNode* copy = new TreeNode(node->val);`: make a new box on the heap with the same number.
- `copy->left = mirror(node->right);`: the new left side is the mirror of the old right side.
- `copy->right = mirror(node->left);`: the new right side is the mirror of the old left side.
- `return copy;`: hand back the new box.
- `}`: end of the function.

**Why it's wasteful:** time is still O(n), but it allocates a whole second tree with `new`, n extra nodes in memory, and the old tree is left lying around. The problem lets us change the tree we were given, so a copy is pure waste.

Analogy: to rearrange the furniture in your room as its mirror image, you buy a full second set of furniture and set it up in an empty room, instead of just moving the pieces you already have.

## 4. Optimized logic: swap in place, then recurse
At each node, just swap its two child pointers. Then do the same for the two children. When every node has swapped its children, the whole tree is mirrored.

Steps:
- If `root` is `nullptr`, return `nullptr`.
- Swap `root->left` and `root->right`.
- Invert the (new) left subtree.
- Invert the (new) right subtree.
- Return `root`.

Why this helps:
- **Runtime:** each node is visited once and does one swap, O(n). No `new`, so no time spent asking the memory system for boxes.
- **Memory:** no new nodes. The only extra memory is the call stack, one small frame per level: O(h), where `h` is the height (at most 100 here).
- **Order doesn't matter:** you can swap before or after the recursive calls (pre-order or post-order). Both work. Swapping first is easiest to explain.

Analogy: a dance teacher shouts "everyone swap the partner on your left with the one on your right". Each dancer only swaps their own two neighbours, then tells the two of them to do the same. After everyone has done it, the whole line-up is a mirror image.

## 5. Key concepts
- **In-place change:** changing the data you were given instead of building a new copy. Why it helps here: no extra nodes, so less memory and no allocation time. Analogy: repainting your own wall instead of building a new wall next to it.
- **Pointers:** `root->left` and `root->right` are addresses of child boxes. Swapping two pointers only swaps two small numbers (addresses); the boxes themselves don't move. Why it matters: one swap moves a whole subtree at once. Analogy: swapping the name tags on two doors instead of moving everything inside the rooms.
- **`swap(a, b)`:** a standard C++ function that exchanges the values of two variables. Here it exchanges the two pointers. Analogy: two people trading seats.
- **Recursion with a base case:** the function calls itself on smaller trees, and stops at `nullptr`. Why it fits: a tree is made of smaller trees, so "invert me" = "swap my kids, then invert each kid". Analogy: Russian dolls.
- **Pre-order traversal:** handle the current node first (the swap), then the children. Why it matters: it's the same DFS walk as 104, just with a different action at each node.
- **Returning the root:** LeetCode wants the root back. The root box is the same box; only the arrows under it changed.

## 6. Code
```cpp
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
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects your answer in.
- `public:`: everything below can be called from outside the class (LeetCode's tester calls it).
- `TreeNode* invertTree(TreeNode* root) {`: takes a pointer to the root box and returns a pointer to the root of the flipped tree. `TreeNode*` means "address of a TreeNode".
- `if (!root) return nullptr;            // empty tree: nothing to flip`: `!root` is true when `root` is `nullptr`. An empty tree's mirror is empty. This is also where the recursion stops at the bottom of each branch.
- `swap(root->left, root->right);        // mirror this node's two children`: `root->left` follows the arrow from the node to its left-child pointer. `swap` exchanges the two pointers, so whatever hung on the left now hangs on the right, and the other way round.
- `invertTree(root->left);               // then mirror everything below`: flip the subtree that is now on the left. We don't need its return value, because it returns the same pointer we passed in.
- `invertTree(root->right);`: flip the subtree that is now on the right.
- `return root;                          // same root, now mirrored`: give back the root. It's the same box we got; everything under it has been mirrored.
- `}`: end of the function.
- `};`: end of the class. The semicolon is required after a class in C++.

## 8. Dry run (`root = [4, 2, 7, 1, 3, 6, 9]`)
| Step | Call | Action | Tree after this step (level order) |
|---|---|---|---|
| 1 | invertTree(4) | swap 2 and 7 | 4, 7, 2, 6, 9, 1, 3 |
| 2 | invertTree(7) | swap 6 and 9 | 4, 7, 2, 9, 6, 1, 3 |
| 3 | invertTree(9), invertTree(6) | leaves: swap two nullptrs, nothing visible | same |
| 4 | invertTree(2) | swap 1 and 3 | 4, 7, 2, 9, 6, 3, 1 |
| 5 | invertTree(3), invertTree(1) | leaves | same |

The call stack is at most 3 frames tall (4 → 7 → 9), the tree's height.

Answer: `[4, 7, 2, 9, 6, 3, 1]`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (build a mirrored copy) | O(n) | O(n) new nodes + O(h) stack | allocates a second tree |
| In-place swap (ours) | O(n) | O(h) | one swap per node, only the call stack |

`h` is the height: about `log n` for a balanced tree, up to `n` for a straight line. With at most 100 nodes the stack is tiny. A BFS with a queue also works in O(n), but its queue can hold a whole level; recursion is shorter here and uses no heap memory.

## 10. Tricky parts
- **Empty tree:** check `nullptr` before touching `root->left`.
- **Swap the pointers, not the values.** Swapping only `root->left->val` and `root->right->val` would flip one level but not the shapes below, and it crashes when one child is missing.
- **Leaves:** a leaf swaps two `nullptr`s. That's harmless, so no special case is needed.
- **After the swap, "left" is the old right.** That's fine because we invert both sides anyway.

## 11. Common mistakes
- Writing `root->left = invertTree(root->right); root->right = invertTree(root->left);`: the second line uses the already-overwritten left pointer, so one subtree is lost. Save one pointer first, or use `swap`.
- Forgetting `return root;` and returning nothing.
- Only swapping at the root and forgetting to recurse.
- Making a copy with `new` when the problem allows changing the tree in place.

## 12. Pattern
**Tree recursion / DFS: "do something at this node, then let the children do the same."** Same family as 104. Maximum Depth.

Other problems that use it:
- 100. Same Tree
- 101. Symmetric Tree (compare a tree with its mirror)
- 617. Merge Two Binary Trees
- 543. Diameter of Binary Tree
- 112. Path Sum

## 13. Memory trick
**"Swap your kids, then tell them to do the same."**

Picture a parent holding a child in each hand. They cross their arms so the children switch sides, then whisper to each child, "now you swap yours." The whisper travels down the family until it reaches people with empty hands.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need to mirror the tree, so every node's left and right children swap. Can I modify the input tree, or should I return a new one?" Asking this shows you think about side effects.
2. **Brute force first:** "I could build a new mirrored copy recursively. That's O(n) time but also O(n) extra nodes."
3. **Spot the waste:** "If I'm allowed to change the tree, I don't need new nodes. Swapping two pointers moves whole subtrees at once."
4. **The improvement:** "At each node: if null, return; swap left and right; recurse on both. O(n) time, O(h) space for the call stack."
5. **Mention the alternative:** "An iterative BFS with a queue works too and avoids deep recursion on a very skewed tree."
6. **Edge cases:** empty tree, single node, a tree that's a straight line, a node with only one child.
7. **What interviewers look for:** a correct base case, swapping pointers (not values), not losing a subtree by overwriting a pointer too early, and stating space as O(h) rather than O(1). This problem is famous for being short, so they also check that you explain it clearly and calmly.
