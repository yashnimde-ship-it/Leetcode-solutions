# 1791. Find Center of Star Graph (Easy) · Daily Question, 2026-12-31

## 1. Problem in simple words
A **star graph** has `n` points (called nodes, numbered 1 to `n`). One special node, the **center**, is connected to every other node, and there are no other connections. So there are exactly `n - 1` lines (called edges), and every edge touches the center.

You get the list of edges, each as a pair `[u, v]`. Return the center.

`n` goes from 3 to 100,000. The input is always a valid star. This is your first **graph** problem.

## 2. Example
```
    4
    |
1 — 2 — 3        edges = [[1,2], [2,3], [4,2]]  → 2
```
- `edges = [[1,2], [5,1], [1,3], [1,4]]` → `1`

## 3. Brute force
A first idea: count how many edges touch each node. The center touches all `n - 1` edges; every other node touches only one.

Steps:
- Make a count array of size `n + 1` (nodes are 1 to `n`).
- For each edge `[u, v]`, add 1 to `count[u]` and `count[v]`.
- Return the node whose count is `n - 1` (where `n = edges.size() + 1`).

```cpp
int findCenter(vector<vector<int>>& edges) {
    int n = edges.size() + 1;
    vector<int> degree(n + 1, 0);
    for (auto& e : edges) {
        ++degree[e[0]];
        ++degree[e[1]];
    }
    for (int v = 1; v <= n; ++v)
        if (degree[v] == n - 1) return v;
    return -1;
}
```
- `int findCenter(vector<vector<int>>& edges) {`: the function; returns the center's number.
- `int n = edges.size() + 1;`: a star with `n` nodes has `n - 1` edges, so `n` is one more than the edge count.
- `vector<int> degree(n + 1, 0);`: one counter per node; size `n + 1` so we can use numbers 1 to `n` directly as positions.
- `for (auto& e : edges) {`: look at every edge. `auto&` reads it without copying.
- `++degree[e[0]];`: one more edge touches the first end.
- `++degree[e[1]];`: and the second end.
- `}`: end of the counting loop.
- `for (int v = 1; v <= n; ++v)`: check every node.
- `if (degree[v] == n - 1) return v;`: the one connected to everyone is the center.
- `return -1;`: never reached for a valid star.
- `}`: end of the function.

**Why it's wasteful:** it reads all `n - 1` edges and builds an array of `n + 1` numbers (up to 100,001 ints, about 400 KB), when the answer is already decided by the first two edges.

Analogy: to find the person everybody in a class has shaken hands with, you write down every handshake in the school register, when asking just two people "who did you shake hands with?" would do.

## 4. Optimized logic: look at only two edges
The center is in **every** edge. So it is in edge 0 and in edge 1. Any other node appears in only one edge. So the center is the node that edge 0 and edge 1 **share**.

Steps:
- Let `a = edges[0][0]`.
- If `a` is one of the two ends of `edges[1]`, then `a` is the center.
- Otherwise the center is the other end of edge 0, `edges[0][1]`.

Why this helps:
- **Runtime:** four number reads and at most two comparisons, O(1). It doesn't matter if there are 3 nodes or 100,000.
- **Memory:** one `int`, O(1). No count array.
- **Why it's always correct:** the two ends of edge 0 are the center and one leaf. The leaf appears in no other edge, so it can't be in edge 1. The center is in edge 1. So the shared node must be the center.

Analogy: in a wheel, every spoke touches the hub. Pick up any two spokes: the only point they both touch is the hub.

## 5. Key concepts
- **Graph:** a set of nodes (points) joined by edges (lines). Why it matters: many problems (maps, friendships, networks) are graphs. Analogy: cities joined by roads.
- **Edge list:** a graph given as a list of pairs `[u, v]`, one per edge. Analogy: a list of all the roads, each written as "from city A to city B".
- **Degree:** the number of edges touching a node. In a star, the center's degree is `n - 1` and every leaf's degree is 1. Analogy: the number of handshakes each person did.
- **Using the problem's guarantee:** the input is promised to be a valid star, so we don't need to check it. Why it helps: the guarantee lets two edges decide the answer. Analogy: if you know a box holds exactly one red ball and the rest are blue, the first red ball you see is the one.
- **Ternary operator `? :`:** `condition ? x : y` gives `x` if the condition is true, otherwise `y`. Why it helps: the whole answer fits in one line. Analogy: "if it rains, umbrella, else sunglasses".
- **Reference parameter `&`:** `vector<vector<int>>& edges` lets us read LeetCode's list without copying 100,000 pairs.

## 6. Code
```cpp
class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int a = edges[0][0];                   // the center is in every edge, so it is in the first two
        return (a == edges[1][0] || a == edges[1][1]) ? a : edges[0][1];
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects your answer in.
- `public:`: everything below can be called from outside the class (LeetCode's tester calls it).
- `int findCenter(vector<vector<int>>& edges) {`: takes the edge list (a list of 2-number lists) by reference and returns the center as an `int`.
- `int a = edges[0][0];                   // the center is in every edge, so it is in the first two`: `edges[0]` is the first edge, and `[0]` picks its first end. This is one of the two candidates. There are always at least 2 edges because `n ≥ 3`.
- `return (a == edges[1][0] || a == edges[1][1]) ? a : edges[0][1];`: if `a` appears in the second edge (as either end), `a` is shared, so it's the center. Otherwise the shared node must be the other end of the first edge, `edges[0][1]`.
- `}`: end of the function.
- `};`: end of the class. The semicolon is required after a class in C++.

## 8. Dry run
`edges = [[1,2], [2,3], [4,2]]`

| Step | Value | Note |
|---|---|---|
| a = edges[0][0] | 1 | candidate |
| edges[1] | [2, 3] | does it contain 1? no |
| answer | edges[0][1] = 2 | the other end of edge 0 |

Answer: `2`.

`edges = [[1,2], [5,1], [1,3], [1,4]]`: `a = 1`; `edges[1] = [5, 1]` contains 1, so the answer is `1`. Edges 2 and 3 are never read.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (count degrees) | O(n) | O(n) | reads every edge, array of n + 1 counters |
| Shared node of the first two edges (ours) | O(1) | O(1) | four reads, two comparisons |

## 10. Tricky parts
- **The center can be either end of an edge.** `[2, 1]` and `[1, 2]` mean the same edge, so check both ends of edge 1.
- **Nodes are numbered from 1,** so a count array (in the brute force) needs size `n + 1`.
- **It only works because the graph is guaranteed to be a star.** For a general graph you'd need to count degrees.

## 11. Common mistakes
- Checking only `a == edges[1][0]` and forgetting `edges[1][1]`.
- Assuming the center is always `edges[0][0]` (the first example breaks that).
- Comparing `edges[0][0] == edges[0][1]`: those are the two ends of the same edge, never equal.
- Building an adjacency list (a full graph structure) for a problem that needs two edges.

## 12. Pattern
**Graph degree: count how many edges touch each node.** Here the guarantee shortcuts it to "the shared node of two edges".

Other problems that use degrees:
- 997. Find the Town Judge (in-degree and out-degree)
- 1615. Maximal Network Rank
- 2285. Maximum Total Importance of Roads
- 1971. Find if Path Exists in Graph (the next step: walking a graph)

## 13. Memory trick
**"Two spokes meet at the hub."**

Picture a bicycle wheel. Pull out any two spokes and hold them up: the only end they have in common is the one that was plugged into the hub. You never need to look at the rest of the wheel.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "The graph is a star: one center connected to all other nodes, and no other edges. I return the center. Is the input always a valid star?" (Yes.)
2. **Brute force first:** "Count the degree of every node; the center has degree n − 1. That's O(n) time and O(n) space."
3. **Spot the waste:** "Every edge contains the center, and every other node is in exactly one edge. So any two edges share exactly one node: the center."
4. **The improvement:** "Take the first edge's first node. If it's in the second edge, it's the center; otherwise the first edge's second node is. O(1) time and O(1) space."
5. **Prove it briefly:** "The first edge is center + one leaf. That leaf is in no other edge, so it can't appear in edge 2. Only the center can."
6. **Edge cases:** the center listed first or second in an edge, the smallest star (n = 3, two edges).
7. **What interviewers look for:** using the problem's guarantee instead of building a general graph, a short proof that the shortcut is correct, and knowing the degree-counting approach for when the graph isn't a star (like 997. Find the Town Judge).
