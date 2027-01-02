# 112. Path Sum (Easy)

## 1. Problem in simple words
You get the `root` of a binary tree and a number `targetSum`. A **root-to-leaf path** starts at the root and walks down, one child at a time, until it reaches a **leaf** (a node with no children). Return `true` if some root-to-leaf path has values that add up to exactly `targetSum`, and `false` otherwise.

The tree has 0 to 5,000 nodes, values between -1,000 and 1,000, and `targetSum` between -1,000 and 1,000. Values can be **negative**, so you can't stop early just because a sum got "too big".

This builds on 104. Maximum Depth of Binary Tree and 543. Diameter of Binary Tree: each node asks its children a question and combines their answers.

## 2. Example
```
        5
       / \
      4   8
     /   / \
    11  13  4
   /  \      \
  7    2      1

targetSum = 22  → true   (5 → 4 → 11 → 2 = 22)
root = [1,2,3], targetSum = 5 → false  (paths are 1+2=3 and 1+3=4)
root = [],      targetSum = 0 → false  (an empty tree has no path at all)
root = [1,2],   targetSum = 1 → false  (node 1 is not a leaf: it has child 2)
```

## 3. Brute force
A first idea: write down **every** root-to-leaf path sum in a list, then check whether `targetSum` is in the list.

Steps:
- Walk the tree, carrying the sum of the path so far.
- At each leaf, push that sum into a vector `sums`.
- At the end, search `sums` for `targetSum`.

```cpp
void collect(TreeNode* node, int sum, vector<int>& sums) {
    if (!node) return;
    sum += node->val;
    if (!node->left && !node->right) { sums.push_back(sum); return; }
    collect(node->left, sum, sums);
    collect(node->right, sum, sums);
}
bool hasPathSum(TreeNode* root, int targetSum) {
    vector<int> sums;
    collect(root, 0, sums);
    return find(sums.begin(), sums.end(), targetSum) != sums.end();
}
```
- `void collect(TreeNode* node, int sum, vector<int>& sums) {`: a helper that visits `node`; `sum` is the path total above it; `sums` is passed by reference (`&`) so every call adds to the same list instead of a copy.
- `if (!node) return;`: no node here (we fell off the tree), so nothing to record.
- `sum += node->val;`: include this node in the path total.
- `if (!node->left && !node->right) { sums.push_back(sum); return; }`: a leaf ends a path, so save its total and stop.
- `collect(node->left, sum, sums);`: keep walking down the left side.
- `collect(node->right, sum, sums);`: and down the right side.
- `}`: end of the helper.
- `bool hasPathSum(TreeNode* root, int targetSum) {`: the function LeetCode calls.
- `vector<int> sums;`: an empty list for all path totals.
- `collect(root, 0, sums);`: fill it, starting with a total of 0.
- `return find(sums.begin(), sums.end(), targetSum) != sums.end();`: `find` scans the list; if it didn't reach the end, the target is there.
- `}`: end of the function.

**Why it's wasteful:** the time is fine, O(n), but it always visits **every** node, even when the very first path already works, and it stores one number per leaf (up to about n/2 numbers) that we never need after checking. 

Analogy: you want to know whether any road from your house reaches the station in exactly 22 minutes. The brute force drives every road, writes every time in a notebook, and only reads the notebook at the end, instead of stopping the moment one road takes 22 minutes.

## 4. Optimized logic
Flip the question around: instead of carrying "how much have I walked", carry **"how much is still left to find"**.

- At each node, subtract its value from `targetSum`. The new number is what the rest of the path must add up to.
- If the node is a **leaf**, the path ends here: it works only if what's left is exactly `0`.
- Otherwise ask the left child the same question with the smaller target, then the right child. If either says yes, the answer is yes.
- An empty spot (`nullptr`) can never complete a path, so it says no.

Why this is better:
- **Runtime:** `||` stops as soon as the left side says `true`, so the right side is never even visited. On lucky trees we finish after one path.
- **Memory:** no list of sums. The only extra memory is the recursion stack, one small frame per level: O(h), where h is the tree's height.

Analogy: a shopping budget. You start with ₹22, and at every shop on the road you pay the price. When you reach the end of the road (a leaf), you check your wallet: exactly ₹0 left means this road was the one.

## 5. Key concepts
- **Leaf node:** a node whose `left` and `right` are both `nullptr`. *Why it helps here:* the problem counts only paths that end at a leaf, so this check decides when a path is finished. *Analogy:* the last stop on a bus route; a stop in the middle doesn't count as the end.
- **Recursion on trees (DFS, depth-first search):** a function that handles one node and calls itself on the children. *Why it helps here:* every subtree is a smaller tree with the same question ("is there a path to a leaf with this sum?"), just with a smaller target. *Analogy:* a manager asks two team leads the same question, and each team lead asks their own team.
- **Remaining-target trick:** pass `target - value` down instead of a running total plus the original target. *Why it helps here:* one number travels down instead of two, and the leaf check becomes a simple `== 0`. *Analogy:* counting down the kilometres left on a trip instead of counting up and comparing with the total.
- **Short-circuit `||`:** in `a || b`, if `a` is `true`, C++ never runs `b`. *Why it helps here:* the right subtree is skipped once a path is found on the left. *Analogy:* once one friend says "I have an umbrella", you stop asking the others.
- **Base case:** the simple case that ends the recursion, here `if (!root) return false;`. *Why it helps here:* without it, the function would try to read `root->val` on `nullptr` and crash. *Analogy:* the bottom step of a staircase, where you stop walking down.

## 6. Code
```cpp
class Solution {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) return false;                      // empty spot: no path here
        targetSum -= root->val;                       // what is still needed below this node
        if (!root->left && !root->right) return targetSum == 0; // leaf: did we hit exactly 0?
        // try the left branch first; || stops early if it already worked
        return hasPathSum(root->left, targetSum) || hasPathSum(root->right, targetSum);
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wants the answer inside a class named `Solution`.
- `public:`: makes the function below callable from outside the class (LeetCode's test code calls it).
- `bool hasPathSum(TreeNode* root, int targetSum) {`: returns `true`/`false`. `root` is a pointer to the top node (it can be `nullptr` for an empty tree). `targetSum` is a copy of the number, so changing it here doesn't affect the caller's value.
- `if (!root) return false;                      // empty spot: no path here`: `!root` means "root is `nullptr`". An empty tree, or the missing child of a node, can't finish a path, so the answer from here is `false`.
- `targetSum -= root->val;                       // what is still needed below this node`: `-=` subtracts in place. `root->val` reads the value stored in the node the pointer points to. Now `targetSum` is the amount the rest of the path must add up to.
- `if (!root->left && !root->right) return targetSum == 0; // leaf: did we hit exactly 0?`: both children missing means this is a leaf, so the path ends here. `targetSum == 0` is itself a `bool`: `true` if the path's values added up exactly, `false` if not.
- `// try the left branch first; || stops early if it already worked`: a comment line explaining the next line.
- `return hasPathSum(root->left, targetSum) || hasPathSum(root->right, targetSum);`: ask the left subtree with the smaller target; if it says `true`, `||` stops and returns `true` without visiting the right subtree. Otherwise ask the right subtree and return its answer. A missing child just returns `false` from the first line.
- `}`: end of the function.
- `};`: end of the class. The `;` after a class's closing brace is required in C++.

## 8. Dry run
Tree from the example, `targetSum = 22`. "Left" shows the value of `targetSum` after subtracting the node.

| Call on node | Left to find | Leaf? | Result |
|---|---|---|---|
| 5 | 22 − 5 = 17 | no | ask 4 |
| 4 | 17 − 4 = 13 | no | ask 11 |
| 11 | 13 − 11 = 2 | no | ask 7 |
| 7 | 2 − 7 = −5 | yes | −5 ≠ 0 → false |
| back at 11 | 2 | | left said false, ask 2 |
| 2 | 2 − 2 = 0 | yes | 0 == 0 → **true** |
| back at 11 | | | false or true → true |
| back at 4 | | | true (right child of 4 is never asked) |
| back at 5 | | | true, and the whole right side (8, 13, 4, 1) is **never visited** |

Answer: `true`. Only 5 of the 9 nodes were touched.

## 9. Complexity
- **Brute force:** time O(n), it always visits all n nodes; space O(n) in total: up to about n/2 stored sums plus O(h) recursion stack.
- **Optimized:** time O(n) in the worst case (no path works, so we must try them all), but it often stops early; space O(h) for the recursion stack only. For a balanced tree h ≈ log n (about 13 for 5,000 nodes); for a tree shaped like a straight line h = n = 5,000, which is still a small stack.
- **Trade-off:** none to pick here: the optimized version is better on both time and memory. An iterative version with your own stack would use the same O(h) memory with more code, so recursion wins on simplicity.

## 10. Tricky parts
- **"Leaf" really means no children.** In `[1,2]` with target 1, node 1 alone sums to 1, but node 1 has a child, so it is **not** a path end. The answer is `false`.
- **Empty tree with target 0 is `false`.** There is no path at all, so there is no path that sums to 0.
- **Negative values** mean a path can go over the target and come back down (like `-2 → -3` for target `-5`), so never stop early because "the sum is already too big".

## 11. Common mistakes
- Checking `targetSum == 0` at a `nullptr` instead of at a leaf. Then in `[1,2]` with target 1, the missing right child of 1 would wrongly say `true`.
- Returning `true` at a node that is not a leaf just because the sum matches there.
- Pruning with `if (targetSum < 0) return false;`: wrong, because negative values can bring the sum back.
- Writing `&&` instead of `||` in the last line: a path only needs to exist on **one** side.

## 12. Pattern
**Top-down DFS carrying a value** (pass information from parent to child). You've seen the bottom-up version in 104 and 543, where children report back up. Here the parent sends something down.

Other problems with this pattern: 113. Path Sum II (list the paths themselves), 129. Sum Root to Leaf Numbers, 257. Binary Tree Paths, 437. Path Sum III, 1448. Count Good Nodes in Binary Tree.

## 13. Memory trick
**"Pay at every node, check your wallet at the leaf."**

Picture walking down the tree with ₹22 in your pocket. Each node is a shop that takes its value. Only at the end of the road, the leaf, do you open your wallet: exactly ₹0 means you found the path. Halfway down the road doesn't count, and an empty road never gets you there.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need a path that starts at the root and ends at a leaf, with values adding up to the target. Values can be negative, and an empty tree returns false, right?" Asking about negative values and about what counts as a leaf shows care.
2. **Brute force:** "I could collect every root-to-leaf sum in a list and then search it. That's O(n) time but stores a number per leaf and never stops early."
3. **Spot the waste:** "I don't need all the sums, only a yes or no, and I can stop at the first yes."
4. **The improvement:** "I'll pass the remaining target down, subtracting each node's value. At a leaf I check whether it's zero. I combine children with `||`, which stops early. Time O(n), space O(h) for the recursion stack."
5. **Edge cases:** empty tree, a single node, a node with only one child (the missing child must not count as a leaf), negative values, the target reached halfway down a path.
6. **What interviewers look for:** a correct leaf check (the most common bug), a clear base case, knowing that `||` short-circuits, and stating space as O(h), not O(1), because recursion uses the stack. A good follow-up to offer: "If you want the paths themselves, that's Path Sum II, where I'd add backtracking with a vector."
