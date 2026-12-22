# 141. Linked List Cycle (Easy)

## 1. Problem in simple words
You get the first node of a linked list. Normally, if you keep following `next`, you eventually reach `nullptr` (the end). But in some lists, the last node points back to an earlier node, so you'd go round and round forever. Return `true` if the list has such a loop (a **cycle**), and `false` if it ends normally.

`pos` in the examples only shows you where the loop goes back to. Your function never receives it.

## 2. Example
- `head = [3, 2, 0, -4]`, `pos = 1` → `true`. The last node (-4) points back to the node with value 2.
- `head = [1, 2]`, `pos = 0` → `true`. Node 2 points back to node 1.
- `head = [1]`, `pos = -1` → `false`. No loop.

## 3. Brute force
Remember every node you visit. If you ever arrive at a node you've seen before, there's a loop.

Steps:
- Keep a set of visited node addresses.
- Walk the list. For each node, if it's already in the set, return `true`; otherwise add it.
- If you reach `nullptr`, return `false`.

```cpp
unordered_set<ListNode*> seen;
for (ListNode* p = head; p; p = p->next) {
    if (seen.count(p)) return true;
    seen.insert(p);
}
return false;
```
- `unordered_set<ListNode*> seen;`: a hash set that stores node addresses (not values, since two different nodes can have the same value).
- `for (ListNode* p = head; p; p = p->next) {`: walk from the head, stopping when `p` becomes null.
- `if (seen.count(p)) return true;`: `count` returns 1 if `p` is in the set. Seeing a node twice means we've looped.
- `seen.insert(p);`: remember this node.
- `return false;`: we reached the end, so there's no loop.

**Why it's not ideal:** it's O(n) time, which is fine, but it uses O(n) extra memory for the set, and hash sets are heavy (each entry needs its own small allocation). The follow-up asks for O(1) memory.

Analogy: walking through a big maze and dropping a coin at every junction. It works, but you need a bag full of coins as big as the maze.

## 4. Optimized logic
**Floyd's tortoise and hare: two pointers, one slow (1 step) and one fast (2 steps).**

Steps:
- Start `slow` and `fast` both at `head`.
- Repeat while `fast` and `fast->next` exist:
  - Move `slow` one step and `fast` two steps.
  - If they point to the same node, there's a loop: return `true`.
- If `fast` hits the end, there's no loop: return `false`.

Why it works: if there's no loop, the fast pointer simply reaches the end first. If there is a loop, both pointers end up inside it, and every step the fast one gains exactly one node on the slow one. So the gap shrinks 1 by 1 and they must land on the same node; fast can't "jump over" slow.

Why this helps:
- **Runtime:** O(n). Slow walks at most around the list once before fast catches it.
- **Memory:** O(1): two pointers instead of a set with up to 10,000 entries. This is a big win on LeetCode's memory chart and also faster, since there's no hashing.

Analogy: two runners on a track. If the track is a straight road, the fast runner just reaches the finish line. If it's a circular track, the fast runner will eventually lap the slow one and they'll meet side by side.

## 5. Key concepts
- **Cycle in a linked list:** some node's `next` points back to an earlier node, so walking never ends. Analogy: a road sign that sends you back to a town you already passed.
- **Comparing addresses, not values:** `slow == fast` checks if they point to the same node in memory. Two different nodes can share a value, so comparing `val` would be wrong.
- **Two speeds (fast/slow pointers):** the speed difference is what makes them meet inside a loop. Analogy: an hour hand and a minute hand always meet again on a clock.
- **Safe stepping (`fast && fast->next`):** before `fast` jumps two nodes, we check both nodes exist, so we never read `nullptr->next` (which would crash).
- **O(1) extra space:** the algorithm's memory doesn't grow with the list.

## 6. Code
```cpp
class Solution {
public:
    bool hasCycle(ListNode *head) {
        ListNode* slow = head;           // moves 1 step at a time
        ListNode* fast = head;           // moves 2 steps at a time
        while (fast && fast->next) {     // fast reached the end means no cycle
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) return true;   // they met inside a loop
        }
        return false;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode's tester call the function.
- `bool hasCycle(ListNode *head) {`: takes a pointer to the first node and returns `true` or `false`. `ListNode *head` and `ListNode* head` mean the same thing; the space position doesn't matter.
- `ListNode* slow = head;`: the slow pointer (tortoise) starts at the head.
- `ListNode* fast = head;`: the fast pointer (hare) also starts at the head.
- `while (fast && fast->next) {`: keep going only if `fast` can safely take two steps. If `fast` is null or its next is null, the list ends, so there's no loop. Because `&&` stops early, `fast->next` is only read when `fast` isn't null. This also handles an empty list (`head == nullptr`).
- `slow = slow->next;`: tortoise moves one node.
- `fast = fast->next->next;`: hare moves two nodes.
- `if (slow == fast) return true;`: if both point to the very same node, the hare has lapped the tortoise inside a loop. We check after moving, because at the start they're equal for a different reason.
- `}`: end of the loop.
- `return false;`: the hare reached the end, so there's no loop.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`head = [3, 2, 0, -4]`, tail points back to node "2")
Nodes: A(3) → B(2) → C(0) → D(-4) → back to B.

| Step | slow | fast | Same? |
|---|---|---|---|
| start | A | A | (not checked) |
| 1 | B | C | no |
| 2 | C | B (C→D→B) | no |
| 3 | D | D (B→C→D) | yes, return true |

With `head = [1]`: `fast = A`, `fast->next = nullptr`, so the loop never runs. Return `false`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (hash set) | O(n) | O(n) | store every visited node |
| Optimized (Floyd) | O(n) | O(1) | two pointers; fast closes the gap by 1 each step |

No real trade-off: same time, and Floyd's uses constant memory and avoids hashing, so it's faster in practice too.

## 10. Tricky parts
- **Check before the double jump:** `fast->next->next` crashes if `fast->next` is null, which is why the condition checks `fast->next`.
- **Check equality after moving:** both start at `head`, so checking before the first move would wrongly return `true` every time.
- **Empty list:** `head == nullptr` makes the loop condition false straight away.

## 11. Common mistakes
- Comparing `slow->val == fast->val` instead of the pointers.
- Writing `while (fast->next && fast)`: this reads `fast->next` before checking `fast`, and crashes on null.
- Changing node values or links to "mark" visited nodes (destroys the input).
- Starting `fast` at `head->next` without checking `head` first.

## 12. Pattern
**Fast and slow pointers (Floyd's cycle detection).** Also used in:
- 142. Linked List Cycle II (find where the loop starts)
- 876. Middle of the Linked List
- 202. Happy Number
- 287. Find the Duplicate Number
- 234. Palindrome Linked List (find the middle first)

## 13. Memory trick
**"Hare and tortoise: on a loop, the hare laps you."**
Picture a rabbit and a turtle on a circular running track at a school sports day. The rabbit zooms ahead, but because the track is a circle, it comes round from behind and taps the turtle on the shoulder. On a straight road, the rabbit just reaches the finish line and leaves.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I get only the head. Return true if following `next` ever revisits a node. The list can be empty."
2. **Brute force:** "Store each visited node's address in a hash set; a repeat means a cycle. O(n) time and O(n) space."
3. **Spot the waste:** "I don't need to remember every node. I only need to know if I'm going in circles."
4. **The improvement:** "Floyd's algorithm: slow moves 1, fast moves 2. If there's a cycle, fast gains one node per step so they must meet; otherwise fast hits null. O(n) time, O(1) space."
5. **Edge cases:** "Empty list, one node with no loop, one node pointing to itself, a loop back to the head."
6. **What interviewers look for:** the correct null checks, a clear reason why they must meet (gap shrinks by 1, so no jumping over), and knowing the follow-up: to find the start of the loop (problem 142), after they meet, move one pointer back to head and step both by 1; where they meet again is the start.
