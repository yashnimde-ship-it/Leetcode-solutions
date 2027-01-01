# 543. Diameter of Binary Tree (Easy)

## 1. Problem in simple words
You get the root of a binary tree. The **diameter** is the length of the longest path between any two nodes, counted in **edges** (the lines between nodes). The path may or may not pass through the root. Return that length.

The tree has 1 to 10,000 nodes. It builds directly on 104. Maximum Depth: you'll compute heights the same way, and collect one extra number along the way.

## 2. Example
```
        1
       / \
      2   3        → 3
     / \
    4   5
```
The longest path is 4 → 2 → 1 → 3 (or 5 → 2 → 1 → 3): 3 edges.

```
    1
   /               → 1   (just the edge 1 - 2)
  2
```

A path does not have to go through the root: in a tree where the root has one tiny branch and a huge subtree on the other side, the longest path may sit entirely inside that subtree.

## 3. Brute force
A first idea: for every node, imagine the longest path that **bends** at that node (goes down its left side and down its right side). Its length is `height(left) + height(right)`. Try every node and keep the biggest. Computing the heights from scratch each time is the slow part.

Steps:
- Write `h(node)`: the height of a subtree in nodes (0 for empty).
- For each node, compute `h(left) + h(right)`.
- Return the largest of those values over all nodes.

```cpp
int h(TreeNode* n) {
    return n ? 1 + max(h(n->left), h(n->right)) : 0;
}
int diameterOfBinaryTree(TreeNode* root) {
    if (!root) return 0;
    int through = h(root->left) + h(root->right);
    return max({through, diameterOfBinaryTree(root->left), diameterOfBinaryTree(root->right)});
}
```
- `int h(TreeNode* n) {`: a helper for height, like 104. Maximum Depth.
- `return n ? 1 + max(h(n->left), h(n->right)) : 0;`: if the node exists, it's 1 plus its taller side; an empty subtree has height 0. `? :` is a short if/else.
- `}`: end of the helper.
- `int diameterOfBinaryTree(TreeNode* root) {`: the main function, written recursively.
- `if (!root) return 0;`: an empty tree has no path.
- `int through = h(root->left) + h(root->right);`: longest path that bends at this node. Left height counts the edges going down the left (the edge from this node plus the ones below), and the same on the right.
- `return max({through, diameterOfBinaryTree(root->left), diameterOfBinaryTree(root->right)});`: the best path is either the one bending here or the best one inside a subtree. `max({...})` takes the largest of a list.
- `}`: end of the function.

**Why it's slow:** `h` walks the whole subtree, and it's called again at every node. A node deep down gets its height recomputed once for every ancestor. For a long chain of 10,000 nodes that's about 10,000 × 10,000 / 2 = 50 million steps: O(n²).

Analogy: to find the tallest family line through each person in a family tree, you re-interview every descendant for every person, instead of each person just asking their kids once and passing the answer up.

## 4. Optimized logic: compute heights once, and record the best bend on the way
While computing the height of a node, you already have `l` (height of the left side) and `r` (height of the right side). At that exact moment, `l + r` is the longest path bending at this node. So update a running best right there, and return the height as usual.

Steps:
- Keep a member variable `best = 0`.
- Write `height(node)`:
  - If `node` is `nullptr`, return 0.
  - `l = height(node->left)`, `r = height(node->right)`.
  - `best = max(best, l + r)`.
  - Return `1 + max(l, r)`.
- Call `height(root)` once and return `best`.

Why this helps:
- **Runtime:** every node is visited exactly once, so it's O(n) instead of O(n²).
- **Memory:** no extra arrays or maps, just one `int best` and the recursion stack, O(h).

Analogy: each person in the family tree asks their two children "how far down does your line go?", adds the two answers to see how long a chain would be if it passed through them, writes that on a shared whiteboard if it beats the record, and then tells their own parent "my line goes down 1 + the longer of my two".

## 5. Key concepts
- **Height (in nodes):** the number of nodes on the longest downward path from a node; empty is 0. Why it helps: `height(left)` is exactly the number of edges from a node down through its left child to the deepest leaf. Analogy: counting floors below you, including the one you step down to first.
- **"Bend point" of a path:** every path in a tree has one highest node where it turns from going up to going down. Why it helps: trying every node as the bend point covers every possible path. Analogy: every hiking trail over a hill has a summit.
- **Return one thing, record another:** the function returns height (what the parent needs) but updates `best` (what the problem asks). Why it helps: one walk answers both questions. Analogy: a postman who delivers letters and also reads every house's meter on the same round.
- **Member variable as a shared record:** `best` lives in the class, so every recursive call can read and update it. Why it helps: no need to pass it around by reference. Analogy: a single scoreboard everyone in the stadium can see.
- **Post-order traversal:** a node is processed after both its children. Why it helps: you need the children's heights before you can use them. Analogy: a manager can only total the team's hours after each team member reports theirs.

## 6. Code
```cpp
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
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects. Members before `public:` are private.
- `int best = 0;                               // longest path (in edges) seen so far`: a member variable holding the record. It starts at 0 because a single node has diameter 0. LeetCode makes a fresh `Solution` object for each test, so it starts at 0 every time.
- (empty line): just spacing for readability.
- `// Returns the height of this subtree (nodes on the longest downward path)`: comment describing what the helper returns.
- `// and updates best with the longest path that bends at this node.`: and its side job.
- `int height(TreeNode* node) {`: private helper; takes a pointer to a node, returns an `int` height.
- `if (!node) return 0;                    // empty subtree has height 0`: the base case. `!node` is true for `nullptr`.
- `int l = height(node->left);             // height of the left side`: recursively get the left height.
- `int r = height(node->right);            // height of the right side`: recursively get the right height.
- `best = max(best, l + r);                // path going down-left and down-right through node`: `l + r` is the number of edges in the longest path that bends here; keep it if it's a new record.
- `return 1 + max(l, r);                   // this node plus its taller side`: this node's height, for the parent to use.
- `}`: end of the helper.
- `public:`: the part LeetCode can call.
- `int diameterOfBinaryTree(TreeNode* root) {`: the function LeetCode calls.
- `height(root);                           // one walk fills in best`: we call `height` only for its side effect on `best`; its return value (the tree's height) isn't needed, so it's ignored.
- `return best;`: the longest path found.
- `}`: end of the function.
- `};`: end of the class, with the required semicolon.

## 8. Dry run (`root = [1, 2, 3, 4, 5]`)
Calls finish in post-order (children first):

| Node | l | r | l + r | best after | returns |
|---|---|---|---|---|---|
| 4 | 0 | 0 | 0 | 0 | 1 |
| 5 | 0 | 0 | 0 | 0 | 1 |
| 2 | 1 | 1 | 2 | 2 | 2 |
| 3 | 0 | 0 | 0 | 2 | 1 |
| 1 | 2 | 1 | 3 | **3** | 3 |

Answer: `best = 3`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (recompute heights at every node) | O(n²) worst, O(n log n) balanced | O(h) | heights recomputed for every ancestor |
| One-pass height + record (ours) | O(n) | O(h) | each node visited once |

`h` is the tree's height: about 14 for a balanced tree of 10,000 nodes, up to 10,000 for a chain. There's no time-vs-memory trade-off here: the fast version also uses no extra memory beyond the call stack.

## 10. Tricky parts
- **Edges, not nodes.** The answer for `[1, 2]` is 1, not 2. Using heights in nodes and adding `l + r` (without a +1) gives edges automatically.
- **The path may skip the root.** That's why we record `l + r` at every node, not just at the root.
- **Return height, not the diameter,** from the helper. Mixing them up is the classic bug.

## 11. Common mistakes
- Returning `max(l, r)` without the `+ 1`: every height comes out 0.
- Only computing `height(root->left) + height(root->right)` at the root: wrong when the longest path is inside one subtree.
- Using `l + r + 1`: that counts nodes, so every answer is 1 too big.
- Declaring `best` as a local variable inside `height`: it resets on every call and the record is lost.

## 12. Pattern
**"Return one value up, update a global answer on the way" (post-order DFS with a side record).**

Other problems that use it:
- 104. Maximum Depth of Binary Tree (the height part alone)
- 110. Balanced Binary Tree (compare `l` and `r` at each node)
- 124. Binary Tree Maximum Path Sum (same idea with sums, a harder version)
- 687. Longest Univalue Path
- 1522. Diameter of N-Ary Tree

## 13. Memory trick
**"Ask both kids, add for the record, pass up the taller plus one."**

Picture each node as a person holding two measuring tapes that hang down to the deepest leaf on each side. They hold the tapes end to end to measure a path through themselves, shout the number to a scorekeeper, then hand only the longer tape (plus their own step) up to their parent.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "The diameter is the longest path between any two nodes, in edges, and it doesn't have to pass through the root. Is the tree ever empty?" (No, at least one node.)
2. **Brute force first:** "Every path has a highest node where it bends. For each node, the longest path bending there is height(left) + height(right). Computing heights separately for every node is O(n²) on a skewed tree."
3. **Spot the waste:** "I'm recomputing the same heights many times. When I compute a node's height, I already have both children's heights."
4. **The improvement:** "One post-order DFS that returns the height and updates a global best with l + r. O(n) time, O(h) space."
5. **Edge cases:** single node (0), a chain (n - 1), the longest path entirely inside one subtree.
6. **Follow-ups:** "What about weighted edges or values?" Then it's 124. Binary Tree Maximum Path Sum, the same pattern with sums and ignoring negative branches.
7. **What interviewers look for:** realizing the return value (height) and the answer (diameter) are different things, doing it in one pass, and getting edges vs nodes right.
