# 102. Binary Tree Level Order Traversal (Medium)

## 1. Problem in simple words
Given the root of a binary tree, return its values level by level: first the root, then all nodes one step below it (left to right), then all nodes two steps below, and so on. The answer is a list of lists, one inner list per level. The tree has up to 2,000 nodes and can be empty.

Yesterday's 104 went deep first (DFS). This problem goes wide first: your first **BFS** (breadth-first search).

## 2. Example
```
    3
   / \
  9  20
    /  \
   15   7
```
- `root = [3, 9, 20, null, null, 15, 7]` → `[[3], [9, 20], [15, 7]]`
- `root = [1]` → `[[1]]`
- `root = []` → `[]`

## 3. Brute force
One way is to handle the levels one at a time from scratch: first find the tree's height, then, for each level number `d`, walk the whole tree again and collect the nodes at depth `d`.

Steps:
- Compute the height `H` (like 104).
- For `d = 0, 1, ..., H - 1`:
  - Walk the tree from the root, and collect nodes whose depth is `d`, left before right.
  - Add that list to the answer.

```cpp
int height(TreeNode* node) {
    return node ? 1 + max(height(node->left), height(node->right)) : 0;
}
void collect(TreeNode* node, int depth, vector<int>& out) {
    if (!node) return;
    if (depth == 0) { out.push_back(node->val); return; }
    collect(node->left, depth - 1, out);
    collect(node->right, depth - 1, out);
}
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> res;
    for (int d = 0, H = height(root); d < H; ++d) {
        vector<int> level;
        collect(root, d, level);
        res.push_back(level);
    }
    return res;
}
```
- `int height(TreeNode* node) {`: the height function from 104.
- `return node ? 1 + max(height(node->left), height(node->right)) : 0;`: if the node exists, 1 plus the taller side, otherwise 0. `a ? b : c` means "if a then b else c".
- `}`: end of `height`.
- `void collect(TreeNode* node, int depth, vector<int>& out) {`: walk down and collect nodes exactly `depth` steps below `node`. `&` means `out` is the caller's own vector, not a copy.
- `if (!node) return;`: nothing here.
- `if (depth == 0) { out.push_back(node->val); return; }`: we've reached the target level; take this value and don't go deeper.
- `collect(node->left, depth - 1, out);`: one step closer, on the left first.
- `collect(node->right, depth - 1, out);`: then on the right.
- `}`: end of `collect`.
- `vector<vector<int>> levelOrder(TreeNode* root) {`: the main function.
- `vector<vector<int>> res;`: the answer.
- `for (int d = 0, H = height(root); d < H; ++d) {`: one round per level.
- `vector<int> level;`: values for this level.
- `collect(root, d, level);`: walk from the root to depth `d`.
- `res.push_back(level);`: add the level (this copies it).
- `}`: end of the loop.
- `return res;`: the levels.
- `}`: end of the function.

**Why it's slow:** for each level it walks again from the root through every level above it. For a balanced tree that's O(n log n), and for a tree shaped like a straight line it's O(n²). It also copies every level vector.

Analogy: a teacher calls the roll for row 1, then walks back to the door and starts over for row 2, then back to the door again for row 3.

## 4. Optimized logic: BFS with a queue, one level at a time
A **queue** is a line where the first one in is the first one out. Put the root in. Then repeat: the queue holds exactly one level. Count how many nodes it has right now (`size`). Take out exactly that many; for each, record its value and push its children to the back. The children wait in line for the next round, so they become the next level.

Steps:
- If `root` is empty, return an empty list.
- Push `root` into the queue.
- While the queue isn't empty:
  - `size` = current queue size (the number of nodes on this level).
  - Make an empty `level` list and reserve `size` slots.
  - Repeat `size` times: pop the front node, add its value to `level`, push its left child and right child if they exist.
  - Move `level` into the answer.
- Return the answer.

Why this helps:
- **Runtime:** each node goes into the queue once and comes out once: O(n). No walking back from the root.
- **Memory:** the queue holds at most one level plus part of the next, at most about n / 2 nodes. The answer itself needs O(n) anyway.
- **`reserve(size)`:** we know the exact number of values on this level before we start, so we reserve exactly that. The vector never has to grow and copy itself, and it never takes more room than it needs.
- **`move(level)`:** hands the level's memory to the answer instead of copying all its values.

Analogy: a school assembly lets people in row by row. The usher counts the people in the current row, lets exactly that many in, and while they walk in, each one points to their children behind them, who line up as the next row.

## 5. Key concepts
- **BFS (breadth-first search):** visit everything one step away, then everything two steps away, and so on. Why it fits: "level by level" is exactly breadth first. Analogy: ripples spreading out from a stone dropped in water.
- **Queue (`queue<TreeNode*>`):** first in, first out. `push` adds to the back, `front` looks at the first one, `pop` removes it. Why it matters: it keeps the nodes in the right order, so everything from one level comes out before the next level. Analogy: a line at a ticket counter.
- **Freezing the level size:** reading `q.size()` once at the start of a round tells you how many nodes belong to this level, even though children are added to the same queue during the round. Why it matters: this is how you separate levels. Analogy: the usher counts the row before letting anyone in.
- **`reserve(n)`:** asks the vector to set aside room for `n` items in advance, so `push_back` never needs to reallocate. Why it helps: fewer copies, and no extra spare room. Analogy: booking exactly as many seats as there are guests.
- **`move()`:** passes the contents of a container to another without copying each item. After `move(level)`, `level` is empty, which is fine because we make a new one next round. Analogy: handing over a whole box instead of unpacking and repacking it.
- **`vector<vector<int>>`:** a list of lists; each inner list is one level.
- **Pointers and `nullptr`:** we only push a child if it exists (`if (node->left)`), so the queue never holds `nullptr`.

## 6. Code
```cpp
class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> result;
        if (!root) return result;             // empty tree: no levels
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int size = q.size();              // nodes on the current level
            vector<int> level;
            level.reserve(size);              // exactly this level's count
            while (size--) {
                TreeNode* node = q.front();
                q.pop();
                level.push_back(node->val);
                if (node->left) q.push(node->left);    // children wait for the next level
                if (node->right) q.push(node->right);
            }
            result.push_back(move(level));    // move, don't copy
        }
        return result;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: so LeetCode can call the function.
- `vector<vector<int>> levelOrder(TreeNode* root) {`: takes the root and returns a list of levels.
- `vector<vector<int>> result;`: the answer starts empty.
- `if (!root) return result;             // empty tree: no levels`: with no tree, return the empty answer right away (an early return).
- `queue<TreeNode*> q;`: an empty queue that will hold node addresses.
- `q.push(root);`: the first level is just the root.
- `while (!q.empty()) {`: keep going while some level still waits.
- `int size = q.size();              // nodes on the current level`: freeze the count now; children added later belong to the next level. `q.size()` returns an unsigned number, and storing it in an `int` is safe here because there are at most 2,000 nodes.
- `vector<int> level;`: values for this level.
- `level.reserve(size);              // exactly this level's count`: set aside room for exactly `size` values.
- `while (size--) {`: run the inner loop exactly `size` times. `size--` checks the current value, then lowers it by one, so it stops after reaching 0.
- `TreeNode* node = q.front();`: look at the first node in line.
- `q.pop();`: remove it from the line (`pop` returns nothing, which is why we read `front` first).
- `level.push_back(node->val);`: record its value.
- `if (node->left) q.push(node->left);    // children wait for the next level`: if it has a left child, put it at the back of the line.
- `if (node->right) q.push(node->right);`: same for the right child, after the left one, so the order is left to right.
- `}`: end of this level's loop.
- `result.push_back(move(level));    // move, don't copy`: add the level to the answer by moving it.
- `}`: end of the outer loop; the queue now holds exactly the next level.
- `return result;`: all levels.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`root = [3, 9, 20, null, null, 15, 7]`)
| Round | Queue at start | size | Popped (pushed children) | level | result |
|---|---|---|---|---|---|
| 1 | [3] | 1 | 3 (push 9, 20) | [3] | [[3]] |
| 2 | [9, 20] | 2 | 9 (none), 20 (push 15, 7) | [9, 20] | [[3], [9, 20]] |
| 3 | [15, 7] | 2 | 15 (none), 7 (none) | [15, 7] | [[3], [9, 20], [15, 7]] |
| end | [] | | | | |

Answer: `[[3], [9, 20], [15, 7]]`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (walk from root for each level) | O(n log n) balanced, O(n²) worst | O(h) stack | re-walks the upper levels every time |
| DFS with a depth parameter | O(n) | O(h) stack | also fine: add each value to `result[depth]` |
| BFS with a queue (ours) | O(n) | O(w) queue, w = widest level | each node in and out once |

The answer itself takes O(n) in every version. Trade-off: the DFS version uses O(h) extra memory (the call stack) and BFS uses O(w) (the queue). For a full, bushy tree w is about n / 2 while h is about log n, so DFS can be a little lighter on memory; for a long, thin tree it's the other way round. BFS is the standard answer because it matches the question's "level by level" shape and has no recursion-depth risk.

## 10. Tricky parts
- **Freeze `size` before the inner loop.** If you write `for (int i = 0; i < q.size(); ++i)`, the size grows as children are pushed, and levels get mixed.
- **Empty tree:** return `[]`, not `[[]]`.
- **Pop after front.** `q.pop()` doesn't hand back the node, so read `q.front()` first.
- **Left before right** when pushing children, or each level comes out reversed.

## 11. Common mistakes
- Using a stack instead of a queue, which gives a depth-first order.
- Pushing `nullptr` children and then crashing on `node->val`.
- Building one big flat list and losing where each level starts.
- Copying the level with `result.push_back(level)` (works, but copies every value).

## 12. Pattern
**BFS level by level with a queue: "count the line, serve exactly that many, let their children queue up."** This is the template for any "per level" tree question, and for shortest paths in unweighted graphs and grids.

Other problems that use it:
- 107. Binary Tree Level Order Traversal II (same, reversed at the end)
- 103. Binary Tree Zigzag Level Order Traversal
- 199. Binary Tree Right Side View (last value of each level)
- 637. Average of Levels in Binary Tree
- 111. Minimum Depth of Binary Tree (stop at the first leaf)
- 994. Rotting Oranges (BFS on a grid)

## 13. Memory trick
**"Count the row, serve the row, kids join the back."**

Picture a canteen line at school. The cook counts how many students are standing in line right now, serves exactly that many, and while each student takes a plate, their little siblings join the end of the line. When the cook has served the counted group, that's one level done.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Return values grouped by depth, left to right within each level. For an empty tree, an empty list?"
2. **Brute force first:** "I could compute the height, and for each depth walk from the root collecting that level. That re-walks the top of the tree every time, up to O(n²)."
3. **Spot the waste:** "I want to visit each node once and still know where one level ends."
4. **The improvement:** "BFS with a queue. At the start of each round, the queue holds exactly one level, so I record its size, pop that many, and push their children. O(n) time, O(width) extra space."
5. **Mention the alternative:** "A DFS that passes the depth and appends to `result[depth]` also works in O(n), with O(h) stack instead of O(width) queue."
6. **Edge cases:** empty tree, single node, a tree that's a straight line (each level has one node), a full tree (the widest last level).
7. **What interviewers look for:** freezing the level size before the inner loop (the classic bug), choosing a queue and explaining why, and small touches like `reserve` and `move`. Expect follow-ups like zigzag order or right side view; say that only the inner loop changes.
