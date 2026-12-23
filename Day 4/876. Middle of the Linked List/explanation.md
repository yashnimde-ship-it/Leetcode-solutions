# 876. Middle of the Linked List (Easy)

## 1. Problem in simple words
You get the first node (`head`) of a singly linked list. Return the **middle node**. If the list has an even number of nodes, there are two middles; return the **second** one.

## 2. Example
- `1 → 2 → 3 → 4 → 5` → return the node with value `3` (5 nodes, the middle is the 3rd).
- `1 → 2 → 3 → 4 → 5 → 6` → return the node with value `4` (6 nodes, the two middles are 3 and 4, and we want the second).

## 3. Brute force
Count the nodes first, then walk to position `count / 2`.

Steps:
- Walk the whole list once and count how many nodes there are.
- Walk again from the head, taking `count / 2` steps.
- Return the node you land on.

```cpp
int count = 0;
for (ListNode* p = head; p; p = p->next) count++;
ListNode* cur = head;
for (int i = 0; i < count / 2; i++) cur = cur->next;
return cur;
```
- `int count = 0;`: start counting at zero.
- `for (ListNode* p = head; p; p = p->next) count++;`: `p` starts at the head and moves to the next node until it becomes `nullptr` (the end). Each step adds 1 to `count`.
- `ListNode* cur = head;`: start a second walk at the head.
- `for (int i = 0; i < count / 2; i++) cur = cur->next;`: move forward `count / 2` times. For 5 nodes that's 2 steps (to node 3); for 6 nodes it's 3 steps (to node 4, the second middle).
- `return cur;`: that's the middle.

**Why it's not the best:** it's O(n) time and O(1) space, which is already fine, but it walks the list **twice** (about 1.5n steps in total). Interviewers want the one-pass version. Another brute force, copying every node into a vector and returning `v[n/2]`, is worse: O(n) extra memory.

Analogy: to find the middle seat in a long train, you first walk to the end counting seats, then walk back to the middle. You covered the train one and a half times.

## 4. Optimized logic
**Slow and fast pointers ("tortoise and hare"): one moves 1 step, the other moves 2 steps. When the fast one reaches the end, the slow one is in the middle.**

Steps:
- Put `slow` and `fast` both at the head.
- While `fast` can still take two steps (`fast` and `fast->next` both exist):
  - Move `slow` one node forward.
  - Move `fast` two nodes forward.
- When the loop stops, `slow` is the middle node. Return it.

Why this helps:
- **Runtime:** one pass. `fast` reaches the end after about n/2 loop rounds, so fewer pointer moves than counting first.
- **Memory:** just two pointers, O(1) extra space. No vector of nodes.
- **Even length gives the second middle for free:** with the loop condition `fast && fast->next`, an even list makes `slow` stop on the second middle, which is exactly what the problem asks for.

Analogy: two friends start at the same end of a running track. One walks, the other runs at twice the speed. When the runner reaches the finish line, the walker is exactly halfway.

## 5. Key concepts
- **Linked list:** a chain of nodes, where each node holds a value and a pointer to the next node. You can't jump to "position 3" directly; you have to walk from the head. Analogy: a treasure hunt where each clue only tells you where the next clue is.
- **`nullptr`:** the "nothing" pointer. The last node's `next` is `nullptr`, which is how we know the list has ended.
- **Slow and fast pointers:** two pointers moving at different speeds. The speed difference tells you something about positions (here: half). Analogy: walker and runner on the same track.
- **Short-circuit `&&`:** in `fast && fast->next`, C++ checks `fast` first. If `fast` is `nullptr`, it stops and never reads `fast->next`, which would crash. Analogy: you check that a door exists before you try to open it.
- **`->`:** reads a field through a pointer. `fast->next` means "the `next` of the node that `fast` points to".

## 6. Code
```cpp
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* middleNode(ListNode* head) {
        ListNode* slow = head;                 // moves 1 step at a time
        ListNode* fast = head;                 // moves 2 steps at a time
        while (fast && fast->next) {           // fast can still take two steps
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;                           // fast hit the end, slow is halfway
    }
};
```

## 7. Code explanation, line by line
- `/** ... */` block: LeetCode's description of `ListNode`, written as a comment. It isn't our code; LeetCode defines the struct for us. Each node has `val` (the number) and `next` (pointer to the following node).
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call the function.
- `ListNode* middleNode(ListNode* head) {`: the function takes a pointer to the first node and returns a pointer to the middle node. `ListNode*` means "pointer to a ListNode".
- `ListNode* slow = head;`: the walker starts at the first node.
- `ListNode* fast = head;`: the runner also starts at the first node.
- `while (fast && fast->next) {`: keep going only if the runner is on a real node **and** there's a node after it, so it can safely jump two steps. Because of short-circuit `&&`, if `fast` is `nullptr` we never touch `fast->next`.
- `slow = slow->next;`: the walker moves one node forward.
- `fast = fast->next->next;`: the runner moves two nodes forward. This is safe because the loop checked that `fast->next` exists; `fast->next->next` may be `nullptr`, which just ends the loop next time.
- `}`: end of the loop.
- `return slow;`: the walker is now at the middle node, so we return it.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run
Odd: `1 → 2 → 3 → 4 → 5`
| Round | slow | fast | Check `fast && fast->next` |
|---|---|---|---|
| start | 1 | 1 | yes |
| 1 | 2 | 3 | yes |
| 2 | 3 | 5 | 5 has no next, stop |

Return node `3`.

Even: `1 → 2 → 3 → 4 → 5 → 6`
| Round | slow | fast | Check |
|---|---|---|---|
| start | 1 | 1 | yes |
| 1 | 2 | 3 | yes |
| 2 | 3 | 5 | yes |
| 3 | 4 | nullptr | fast is null, stop |

Return node `4`, the second middle.

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Count then walk | O(n), about 1.5n steps | O(1) | two passes |
| Copy into vector | O(n) | O(n) | stores every node pointer |
| Slow/fast | O(n), about n/2 loop rounds | O(1) | one pass, two pointers |

No time-vs-memory trade-off: slow/fast is best on both.

## 10. Tricky parts
- **Which middle for even length:** the condition `fast && fast->next` gives the second middle. If you wanted the first middle, you'd use `fast->next && fast->next->next`.
- **Order inside the condition:** `fast` must be checked before `fast->next`, or you crash on `nullptr`.
- **One node:** `fast->next` is `nullptr`, the loop never runs, and we return the head, which is correct.

## 11. Common mistakes
- Writing `while (fast->next && fast)`: reads `fast->next` before checking `fast`, which crashes when `fast` is `nullptr`.
- Writing `while (fast->next != nullptr)` only: crashes on even lists when `fast` becomes `nullptr`.
- Returning `slow->val` instead of `slow`. The function returns the node, not the number.
- Copying nodes into a vector: correct, but wastes O(n) memory.

## 12. Pattern
**Fast and slow pointers on a linked list.**

Other problems that use it:
- 141. Linked List Cycle (Day 3)
- 142. Linked List Cycle II
- 234. Palindrome Linked List (find middle, then reverse the second half)
- 143. Reorder List
- 19. Remove Nth Node From End of List (a "gap" version: one pointer starts n steps ahead)

## 13. Memory trick
**"Runner at the finish, walker at the middle."**

Picture a race on a track: one friend sprints at double speed, the other strolls. The moment the sprinter crosses the finish line, freeze the picture. The stroller is standing exactly at the halfway mark.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Return the middle node; for even length, the second middle. The list has at least one node?" (Yes, 1 to 100 nodes.)
2. **Brute force:** "I could count the nodes, then walk `count / 2` steps. That's O(n) time, O(1) space, but two passes. Or copy nodes into an array, which costs O(n) memory."
3. **Spot the waste:** "The first pass only exists to learn the length. I don't need the length if I move two pointers at different speeds."
4. **The improvement:** "Slow moves 1, fast moves 2. When fast can't move two more, slow is in the middle. One pass, O(n) time, O(1) space."
5. **Edge cases:** "One node returns head. Two nodes returns the second, which matches 'second middle'. I check `fast` before `fast->next` so I never dereference null."
6. **What interviewers look for:** knowing the slow/fast trick by name, choosing the loop condition on purpose to get the correct middle, and mentioning that this same trick finds cycles (Problem 141) and is the first step of harder list problems like 234 and 143.
