# 160. Intersection of Two Linked Lists (Easy)

## 1. Problem in simple words
You get the heads of two singly linked lists, `headA` and `headB`. At some point the two lists may **join** and share the same nodes until the end (like two roads merging into one). Return the first shared node. If they never join, return `nullptr`. Important: "shared" means the **same node in memory**, not just a node with the same number. You must not change the lists.

## 2. Example
- List A: `4 → 1 → 8 → 4 → 5`, list B: `5 → 6 → 1 → 8 → 4 → 5`, joining at the node with value `8` → return that `8` node.
- List A: `2 → 6 → 4`, list B: `1 → 5`, no shared node → return `nullptr`.

Note that in the first example the `1` in A and the `1` in B are **different** nodes with the same value. The first node that is truly shared is the `8`.

## 3. Brute force
Remember every node of list A in a set. Then walk list B; the first node of B that is in the set is the meeting point.

Steps:
- Walk list A and put every node's address into an `unordered_set`.
- Walk list B. For each node, check if its address is in the set. If it is, return it.
- If B ends without a match, return `nullptr`.

```cpp
unordered_set<ListNode*> seen;
for (ListNode* p = headA; p; p = p->next) seen.insert(p);
for (ListNode* p = headB; p; p = p->next)
    if (seen.count(p)) return p;
return nullptr;
```
- `unordered_set<ListNode*> seen;`: a set of node addresses (pointers). It can tell quickly whether it has seen a node.
- `for (ListNode* p = headA; p; p = p->next) seen.insert(p);`: walk A from the head until `p` becomes `nullptr`, and store each node's address.
- `for (ListNode* p = headB; p; p = p->next)`: walk B the same way.
- `if (seen.count(p)) return p;`: `count` is 1 if this exact node was in A. The first such node is where they join.
- `return nullptr;`: no node of B was in A, so they never meet.

**Why it's not the best:** the time is fine, O(a + b), but the set stores every node of A, which is O(a) extra memory, plus hashing work and many small memory allocations. LeetCode's follow-up asks for O(1) memory.

Analogy: to find where two hiking trails meet, you drop a flag at every step of trail A, then walk trail B until you see a flag. It works, but you carried a huge bag of flags.

## 4. Optimized logic
The trouble is that the two lists have different lengths before they join, so two walkers starting at the same time arrive at the join point at different times.

The trick: let both walkers walk **both** lists. Walker `a` walks A, then jumps to the start of B. Walker `b` walks B, then jumps to the start of A. Now each walker covers (A's own part) + (B's own part) + (the shared part) before the second visit to the join point, so they cover **the same distance** and arrive at the join node at the same moment.

If the lists never join, both walkers reach the end (`nullptr`) of their second list at the same moment, so they become equal as `nullptr` and the loop stops.

Steps:
- `a` starts at `headA`, `b` starts at `headB`.
- While `a` and `b` are different nodes:
  - Move `a` one step. If `a` was already at the end (`nullptr`), send it to `headB` instead.
  - Move `b` one step. If `b` was at the end, send it to `headA`.
- When they are equal, return `a`. It's either the join node or `nullptr`.

Why this helps:
- **Runtime:** each walker takes at most `a + b` steps, so O(a + b). No hashing.
- **Memory:** just two pointers, O(1) extra space. That's what LeetCode's follow-up wants and what scores best on the memory chart.
- **No length counting:** another O(1) method first counts both lengths and moves the longer one ahead. The switching trick does the same balancing automatically in one short loop.

Analogy: two friends start running from two different gates of a park, on paths of different lengths that merge before the exit. Each one, after reaching the exit, goes round to the other friend's gate and runs again. Since they both run "my path + your path", they meet exactly where the paths merge.

## 5. Key concepts
- **Node identity vs node value:** two nodes can hold the same number but be different nodes. We compare pointers (`a != b`), which compares addresses, not values. Analogy: two people both named Rahul are still two different people.
- **Linked list walking:** `p = p->next` moves to the next node. `nullptr` marks the end of a list.
- **Balancing lengths by switching lists:** walking A then B and B then A makes both walks the same length, `a + b`. Analogy: two runners on tracks of different length swap tracks halfway so their total distance is equal.
- **The ternary operator `x ? y : z`:** means "if `x` is true, use `y`, otherwise use `z`". `a ? a->next : headB` means "if `a` is a real node, step forward; if it's `nullptr`, jump to `headB`".
- **Why the loop always ends:** after at most `a + b + 1` steps, both walkers are at the join node, or both are at `nullptr`. They can't miss each other because they've walked the same distance.

## 6. Code
```cpp
class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        ListNode *a = headA, *b = headB;
        while (a != b) {                    // meet at the shared node, or both at nullptr
            a = a ? a->next : headB;        // end of A: jump to the start of B
            b = b ? b->next : headA;        // end of B: jump to the start of A
        }
        return a;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable by LeetCode's tester.
- `ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {`: returns a pointer to a node (the meeting node, or `nullptr`). It takes the two heads as pointers. `ListNode` is LeetCode's node type with `val` and `next`.
- `ListNode *a = headA, *b = headB;`: two walkers. Note the `*` before each name: both are pointers.
- `while (a != b) {                    // meet at the shared node, or both at nullptr`: keep walking while the two walkers are on different nodes. Comparing pointers compares node addresses.
- `a = a ? a->next : headB;        // end of A: jump to the start of B`: if `a` is a real node, move it to the next node; if it fell off the end (`nullptr`), restart it at `headB`.
- `b = b ? b->next : headA;        // end of B: jump to the start of A`: the same for `b`, restarting at `headA`.
- `}`: end of the loop.
- `return a;`: `a` equals `b` now: the shared node, or `nullptr` if there is none.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run
A: `4 → 1 → 8 → 4 → 5` (A's own part is `4, 1`), B: `5 → 6 → 1 → 8 → 4 → 5` (B's own part is `5, 6, 1`). Shared part: `8 → 4 → 5`. I'll write nodes as `A4`, `B1` etc. for the own parts and `S8`, `S4`, `S5` for the shared ones.

| Step | a | b | Equal? |
|---|---|---|---|
| start | A4 | B5 | no |
| 1 | A1 | B6 | no |
| 2 | S8 | B1 | no |
| 3 | S4 | S8 | no |
| 4 | S5 | S4 | no |
| 5 | nullptr | S5 | no |
| 6 | B5 (jumped to headB) | nullptr | no |
| 7 | B6 | A4 (jumped to headA) | no |
| 8 | B1 | A1 | no |
| 9 | S8 | S8 | **yes** |

Return `S8`. Each walker took 2 + 3 + 3 = 8 real steps plus one `nullptr` stop before meeting, the same for both.

No-join case: A `2 → 6 → 4`, B `1 → 5`. After 3 + 2 = 5 steps plus the two `nullptr` stops, both are `nullptr` at the same moment, so the loop ends and returns `nullptr`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (hash set) | O(a + b) | O(a) | stores every node of A |
| Optimized (two switching pointers) | O(a + b) | O(1) | each walker takes at most a + b + 1 steps; two pointers |

Same time, but the optimized version uses no extra memory and skips all hashing, so it's faster in practice too.

## 10. Tricky parts
- **Compare nodes, not values:** `a->val == b->val` would wrongly stop at the two different `1` nodes in the example.
- **Switch to the other list's head, not your own:** `a` must jump to `headB`. Jumping back to `headA` would loop forever when the lists don't join.
- **Let the walker sit on `nullptr` for one step:** the code moves to `headB` only on the step after `a` becomes `nullptr`. That one `nullptr` step is what lets both walkers be `nullptr` together when there's no join, which ends the loop.

## 11. Common mistakes
- Comparing `val` instead of the pointers.
- Writing `a = a->next ? a->next : headB;` which skips the `nullptr` step; in the no-join case the walkers never become equal and the loop runs forever.
- Changing the lists (for example, reversing one or marking nodes). The problem says the lists must keep their original structure.
- Assuming both lists have the same length.

## 12. Pattern
**Two pointers on linked lists (balancing distances).** Related to Day 3's 141. Linked List Cycle and Day 4's 876. Middle of the Linked List, where two pointers move at chosen speeds to meet at a useful spot.

Other problems that use it:
- 141. Linked List Cycle
- 142. Linked List Cycle II (find where the cycle starts)
- 876. Middle of the Linked List
- 19. Remove Nth Node From End of List (one pointer gets a head start)
- 1650. Lowest Common Ancestor of a Binary Tree III (the same switching trick on parent pointers)

## 13. Memory trick
**"Walk my road, then yours: we meet where the roads merge."**

Picture two friends walking home from two different schools. Their roads merge into one lane before home. The friend with the shorter road reaches home first, then walks to the other friend's school and starts again, and so does the other friend. Because both of them walk "my road + your road", they bump into each other right at the point where the roads merge.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need the first node that both lists share, by identity, not by value. Return null if none. I can't change the lists. Can there be cycles?" (No.)
2. **Brute force:** "Put A's nodes in a hash set, then walk B and return the first node in the set. O(a + b) time, O(a) space."
3. **Spot the waste:** "The only problem is that the parts before the join have different lengths, so two pointers don't arrive together. If I can even out the distances, I don't need the set."
4. **The improvement:** "Each pointer walks its own list then the other list. Both travel a + b, so they meet at the join node, or both hit null together. O(a + b) time, O(1) space." Mention the other way too: "Or count both lengths and give the longer list's pointer a head start of the difference."
5. **Edge cases:** "No join: both end at null together. Join at the very first node: they're equal at the start. One list empty: one walker is null at once; after switching, both reach null together."
6. **What interviewers look for:** that you compare pointers, not values; that you can **prove** the loop ends (equal distances `a + b`); and that you meet the O(1) memory follow-up. Drawing the two lists as a "Y" shape on the whiteboard makes the explanation much clearer.
