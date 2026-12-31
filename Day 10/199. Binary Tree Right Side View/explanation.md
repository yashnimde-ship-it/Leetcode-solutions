# 199. Binary Tree Right Side View (Medium)

## 1. Problem in simple words
Imagine standing on the **right** side of a binary tree and looking at it. On each level you can only see the node that sticks out furthest to the right. Return the values you can see, from the top level down.

The tree has up to 100 nodes and can be empty. This is a follow-up to yesterday's 102. Binary Tree Level Order Traversal: "level by level" again, but we only keep one node per level.

## 2. Example
```
       1          ← see 1
      / \
     2   3        ← see 3
      \   \
       5   4      ← see 4
```
`root = [1, 2, 3, null, 5, null, 4]` → `[1, 3, 4]`

```
       1          ← see 1
      / \
     2   3        ← see 3
    /
   4              ← see 4 (nothing on its right blocks it)
  /
 5                ← see 5
```
`root = [1, 2, 3, 4, null, null, null, 5]` → `[1, 3, 4, 5]`

- `root = [1, null, 3]` → `[1, 3]`
- `root = []` → `[]`

The tricky part is the second example: the right side view isn't just "keep going right". A left node can be visible if the right side is shorter.

## 3. Brute force
A natural first idea (from 102): do a full level order traversal with a queue, collect every level into its own list, then take the last element of each list.

Steps:
- BFS level by level, storing all nodes of each level in `levels`.
- For each level, push its last value into the answer.

```cpp
vector<int> rightSideView(TreeNode* root) {
    vector<vector<int>> levels;
    queue<TreeNode*> q;
    if (root) q.push(root);
    while (!q.empty()) {
        levels.push_back({});
        for (int k = q.size(); k > 0; --k) {
            TreeNode* node = q.front(); q.pop();
            levels.back().push_back(node->val);
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }
    vector<int> view;
    for (auto& level : levels) view.push_back(level.back());
    return view;
}
```
- `vector<int> rightSideView(TreeNode* root) {`: the function; returns the visible values.
- `vector<vector<int>> levels;`: a list of lists, one inner list per level.
- `queue<TreeNode*> q;`: the BFS waiting line.
- `if (root) q.push(root);`: start with the root, if there is one.
- `while (!q.empty()) {`: while nodes are waiting.
- `levels.push_back({});`: start a new, empty list for this level.
- `for (int k = q.size(); k > 0; --k) {`: the queue now holds exactly this level, so handle that many nodes.
- `TreeNode* node = q.front(); q.pop();`: take the next node out of the line.
- `levels.back().push_back(node->val);`: record its value in the current level's list.
- `if (node->left) q.push(node->left);`: its children join the line for the next level.
- `if (node->right) q.push(node->right);`
- `}`: end of this level.
- `}`: end of BFS.
- `vector<int> view;`: the answer list.
- `for (auto& level : levels) view.push_back(level.back());`: the last value of each level is the rightmost one.
- `return view;`
- `}`: end of the function.

**Why it's wasteful:** time is O(n), which is fine, but it stores **every** value of every level (n numbers in many small vectors), only to throw away all but one per level. The queue can also hold a whole level at once.

Analogy: to find the tallest person in each row of a cinema, you photograph every person in every row, print all the photos, and then pick one per row.

## 4. Optimized logic: depth-first, right child first
Walk the tree with recursion, but always visit the **right** child before the left one, and remember the current depth. The first node you reach at each depth is the rightmost node of that level, because you always go right first.

How do we know a depth is new? The answer list has one value per depth already seen. So if `depth == view.size()`, this is the first time we reach this depth: push the value.

Steps:
- `dfs(node, depth)`:
  - If `node` is `nullptr`, return.
  - If `depth == view.size()`, push `node->val`.
  - `dfs(node->right, depth + 1)`.
  - `dfs(node->left, depth + 1)`.
- Call `dfs(root, 0)` and return `view`.

Why this helps:
- **Runtime:** each node visited once, O(n), with no queue pushes and pops.
- **Memory:** we store only the answer (one number per level) plus the call stack, O(h). The BFS queue can hold up to about n/2 nodes on the widest level; the DFS stack is only as tall as the tree.
- **Trade-off:** for a long, thin tree, the recursion is deep (up to 100 here, which is tiny). For a wide, bushy tree DFS wins clearly on memory. On LeetCode's limits both run in 0 ms; DFS uses a bit less memory.

Analogy: you explore a building floor by floor, always opening the rightmost door first. The first room you step into on each floor is the one you'd see from the right, so you write it down; after that, any other room on that floor is already "behind" it.

## 5. Key concepts
- **Depth-first search (DFS):** go as deep as possible along one branch before backing up. Here we use recursion. Why it fits: we can carry the depth along as a parameter. Analogy: following one hallway to its end before trying the next.
- **Right-first order:** visiting `right` before `left` means the first node seen on each level is the rightmost one. Analogy: reading a line of text right to left, so the first word you read is the last one in the line.
- **Depth as a parameter:** `depth + 1` is passed to the children, so each call knows its level without any extra data structure. Analogy: each floor of a building has its number on the stairs.
- **`depth == view.size()` trick:** the answer list's length equals the number of levels already seen. If the current depth equals that length, the level is new. Why it helps: no separate `seen` array. Analogy: a guest book with one line per floor; if the line for your floor doesn't exist yet, you are the first visitor.
- **Private helper function:** `dfs` is `private` because only `rightSideView` should call it. `vector<int>& view` passes the answer by reference, so every call adds to the same list instead of copying it. Analogy: everyone writes in one shared notebook.
- **BFS vs DFS:** BFS (a queue) naturally goes level by level; DFS (recursion) goes branch by branch. Both work here; knowing both and their memory costs is the real lesson.

## 6. Code
```cpp
class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        vector<int> view;
        dfs(root, 0, view);
        return view;
    }

private:
    void dfs(TreeNode* node, int depth, vector<int>& view) {
        if (!node) return;
        if (depth == (int)view.size())         // first node we meet on this level
            view.push_back(node->val);         // is the rightmost one, because we go right first
        dfs(node->right, depth + 1, view);
        dfs(node->left, depth + 1, view);
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects your answer in.
- `public:`: the next function can be called from outside the class (LeetCode's tester calls it).
- `vector<int> rightSideView(TreeNode* root) {`: takes the root, returns the visible values top to bottom.
- `vector<int> view;`: the answer list, empty at first. We don't `reserve` because we don't know the number of levels in advance.
- `dfs(root, 0, view);`: start the walk at the root, which is depth 0.
- `return view;`: the filled list. C++ moves it out of the function, so it isn't copied.
- `}`: end of `rightSideView`.
- *(empty line)*: just spacing.
- `private:`: what follows is only usable inside the class.
- `void dfs(TreeNode* node, int depth, vector<int>& view) {`: the helper. `void` means it returns nothing; it writes into `view`. The `&` means `view` is the same list as the caller's, not a copy.
- `if (!node) return;`: an empty spot: nothing to see, go back.
- `if (depth == (int)view.size())         // first node we meet on this level`: `view.size()` is how many levels we've already seen. `(int)` turns the unsigned size into a normal `int` so the comparison gives no warning.
- `view.push_back(node->val);         // is the rightmost one, because we go right first`: record this node as the visible one for its level.
- `dfs(node->right, depth + 1, view);`: visit the right child first, one level deeper.
- `dfs(node->left, depth + 1, view);`: then the left child. Its nodes are only recorded on levels the right side didn't reach.
- `}`: end of `dfs`.
- `};`: end of the class. The semicolon is required after a class in C++.

## 8. Dry run (`[1, 2, 3, 4, null, null, null, 5]`)
Tree: 1 has children 2 (left) and 3 (right); 2 has left child 4; 4 has left child 5.

| Call | depth | view.size() before | Action | view after |
|---|---|---|---|---|
| dfs(1) | 0 | 0 | new level → push 1 | [1] |
| dfs(3) | 1 | 1 | new level → push 3 | [1, 3] |
| dfs(3's children) | 2 | 2 | both null, return | [1, 3] |
| dfs(2) | 1 | 2 | 1 ≠ 2, level already seen | [1, 3] |
| dfs(2's right) | 2 | | null | [1, 3] |
| dfs(4) | 2 | 2 | new level → push 4 | [1, 3, 4] |
| dfs(4's right) | 3 | | null | |
| dfs(5) | 3 | 3 | new level → push 5 | [1, 3, 4, 5] |

Answer: `[1, 3, 4, 5]`. Notice 4 and 5 are left children but still visible, because nothing on the right reached depths 2 and 3.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (BFS, store all levels) | O(n) | O(n) | keeps every value plus a queue |
| BFS keeping only the last of each level | O(n) | O(w) | queue holds the widest level, `w` up to about n/2 |
| DFS right-first (ours) | O(n) | O(h) | call stack as tall as the tree |

`h` = height, `w` = widest level. The answer itself takes O(h) and isn't counted as extra. With 100 nodes all of these are fast; DFS uses the least memory on bushy trees, and BFS is safer on extremely deep trees (no deep recursion).

## 10. Tricky parts
- **It's not "always go right".** A short right side lets left nodes show (example 2). That's why we visit both children.
- **Right before left.** Swap the two calls and you get the **left** side view.
- **Empty tree:** `dfs(nullptr, ...)` returns at once and we return an empty list.
- **Depth starts at 0**, so `depth == view.size()` lines up: level 0 is the first entry.

## 11. Common mistakes
- Following only `root->right` down the tree and missing visible left nodes.
- Visiting `left` first and pushing, which gives the left side view.
- Passing `view` by value (`vector<int> view` without `&`): every call gets its own copy, so the answer stays empty.
- In the BFS version, reading `q.size()` inside the loop condition while also pushing children: the level size keeps changing. Save it first.

## 12. Pattern
**Tree traversal with depth tracking: "first node seen at each depth."** It works with BFS (last node of each level) or DFS (right-first).

Other problems that use it:
- 102. Binary Tree Level Order Traversal (Day 9)
- 515. Find Largest Value in Each Tree Row
- 513. Find Bottom Left Tree Value
- 637. Average of Levels in Binary Tree
- 104. Maximum Depth of Binary Tree (Day 8: depth again)

## 13. Memory trick
**"Go right first; first on the floor gets the photo."**

Picture a photographer climbing down a tree, always stepping onto the right branch first. Each time they reach a new floor of the tree for the first time, they snap a photo of whoever is standing there. Anyone they meet later on that floor is hidden behind the first one, so no more photos for that floor.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "For each level, I return the rightmost node's value, top to bottom. Note that a left node can be visible if the right side is shorter." Saying this early shows you spotted the trap.
2. **Brute force first:** "A level order BFS works: keep the last node of each level. O(n) time, O(w) space for the queue."
3. **Spot the waste:** "I don't need the whole level. I only need the first node I see per depth if I visit right before left."
4. **The improvement:** "DFS with a depth parameter, right child first. If depth equals the answer's size, this level is new, so I push the value. O(n) time and O(h) space."
5. **Compare the two:** "BFS uses memory proportional to the widest level, DFS to the height. For a deep, skewed tree I'd pick BFS to avoid deep recursion; for a balanced tree DFS is lighter."
6. **Edge cases:** empty tree, single node, a tree that leans left (all answers come from left children), a tree where the left side is deeper than the right.
7. **What interviewers look for:** noticing that left nodes can be visible, a clean way to detect a new level, passing the result by reference, and being able to explain both the BFS and DFS versions with their costs.
