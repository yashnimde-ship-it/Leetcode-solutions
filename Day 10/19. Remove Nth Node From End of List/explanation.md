# 19. Remove Nth Node From End of List (Medium)

## 1. Problem in simple words
You get the head of a singly linked list and a number `n`. Remove the node that is `n` places from the **end** of the list (n = 1 means the last node), and return the head of the changed list.

The list has 1 to 30 nodes and `n` is always valid (1 ≤ n ≤ length). The follow-up asks: can you do it in **one pass**?

## 2. Example
```
head = 1 → 2 → 3 → 4 → 5,  n = 2
                  ^ 2nd from the end is 4
result = 1 → 2 → 3 → 5
```
- `head = [1], n = 1` → `[]` (the only node is removed, the list becomes empty)
- `head = [1, 2], n = 1` → `[1]`

## 3. Brute force
A first idea: count the nodes, then walk again to the node just before the one to remove.

Steps:
- Walk the whole list once to count its length `len`.
- The node to remove is at position `len - n` (counting from 0).
- If that position is 0, the head itself goes: return `head->next`.
- Otherwise walk `len - n - 1` steps to the node before it and skip over the target.

```cpp
ListNode* removeNthFromEnd(ListNode* head, int n) {
    int len = 0;
    for (ListNode* p = head; p; p = p->next) ++len;
    if (len == n) return head->next;
    ListNode* prev = head;
    for (int i = 0; i < len - n - 1; ++i) prev = prev->next;
    prev->next = prev->next->next;
    return head;
}
```
- `ListNode* removeNthFromEnd(ListNode* head, int n) {`: the function; returns the new head.
- `int len = 0;`: a counter for the number of nodes.
- `for (ListNode* p = head; p; p = p->next) ++len;`: walk from the head until `p` becomes `nullptr`, adding 1 per node.
- `if (len == n) return head->next;`: the n-th from the end is the head, so the list now starts at the second node.
- `ListNode* prev = head;`: start walking from the head again.
- `for (int i = 0; i < len - n - 1; ++i) prev = prev->next;`: stop on the node just before the target.
- `prev->next = prev->next->next;`: point past the target, which unlinks it.
- `return head;`: the head didn't change.
- `}`: end of the function.

**Why it's not ideal:** it's already O(L) time and O(1) memory, so it's fine, but it walks the list **twice** and needs a special case for removing the head. The follow-up asks for one pass.

Analogy: to find the 2nd-last carriage of a train, you walk the whole train counting carriages, then walk back from the front to the right one.

## 4. Optimized logic: two pointers with a gap of n, plus a dummy node
Send a `fast` pointer `n` nodes ahead. Then move `fast` and a `slow` pointer together, one step each. When `fast` falls off the end, `slow` is exactly `n` nodes behind the end, so it sits **just before** the node to remove.

To make "remove the head" work the same way as any other removal, put a fake **dummy** node before the head and start `slow` there.

Steps:
- Make `dummy` whose `next` is `head`.
- `fast = head`, `slow = &dummy`.
- Move `fast` forward `n` times.
- While `fast` isn't `nullptr`: move both one step.
- Now `slow->next` is the target. Unlink it: `slow->next = target->next`, then `delete target`.
- Return `dummy.next` (this is the new head if the old head was removed).

Why this helps:
- **Runtime:** one walk over the list instead of two. Each node is visited at most once by each pointer.
- **Memory:** two pointers and one dummy node on the stack, O(1). No array of nodes, no counting pass.
- **No special case:** the dummy means there is always a node before the target, even when the target is the head.
- **`delete target`:** gives the removed node's memory back. LeetCode doesn't require it, but it's what correct C++ code does, and it costs nothing measurable.

Analogy: two friends hold a rope of length `n` and walk down a corridor. When the front friend reaches the exit door, the back friend is standing exactly `n` steps from the door, without anyone counting the corridor's length.

## 5. Key concepts
- **Linked list:** a chain of nodes, each holding a value and a pointer `next` to the following node. You can only walk forward from the head. Why it matters: you can't jump to "n from the end" directly. Analogy: a treasure hunt where each clue tells you where the next clue is.
- **Two pointers with a fixed gap:** two pointers that move at the same speed but start `n` apart. Why it helps here: when the front one ends, the back one is at the spot we need, in one pass. Analogy: a ruler of length `n` sliding along the list.
- **Dummy (sentinel) node:** a fake node placed before the real head. Why it helps: removing the head becomes the same as removing any node, so no `if` for it. Analogy: a doorstop before the first door, so every door has something in front of it to hold onto.
- **Unlinking a node:** `prev->next = target->next` makes the chain jump over `target`. Why it works: no pointer leads to `target` any more, so the list no longer contains it. Analogy: a bridge built over one stepping stone.
- **`delete`:** frees memory that was created with `new`. Why it matters: a removed node left in memory is a leak in real programs. Analogy: throwing away a stone you took out of the path instead of leaving it lying around.
- **`&dummy`:** `&` here means "the address of". `slow` is a pointer, so it stores the address of `dummy`, which lives on the stack. Analogy: writing down a house's address instead of moving the house.

## 6. Code
```cpp
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(0, head);               // fake node before head, so removing head is not special
        ListNode* fast = head;
        ListNode* slow = &dummy;
        while (n--) fast = fast->next;         // give fast a head start of n nodes
        while (fast) {                         // move both until fast falls off the end
            fast = fast->next;
            slow = slow->next;
        }
        ListNode* target = slow->next;         // slow now sits just before the node to remove
        slow->next = target->next;             // unlink it
        delete target;                         // free its memory
        return dummy.next;                     // the (possibly new) head
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects your answer in.
- `public:`: everything below can be called from outside the class (LeetCode's tester calls it).
- `ListNode* removeNthFromEnd(ListNode* head, int n) {`: takes a pointer to the first node and the number `n`, returns a pointer to the first node of the new list.
- `ListNode dummy(0, head);               // fake node before head, so removing head is not special`: creates a real node on the stack (not with `new`) with value 0 and `next = head`. It disappears automatically when the function ends.
- `ListNode* fast = head;`: the front pointer starts on the first real node.
- `ListNode* slow = &dummy;`: the back pointer starts on the dummy, one node earlier. `&dummy` is the address of `dummy`.
- `while (n--) fast = fast->next;         // give fast a head start of n nodes`: `n--` checks `n` and then makes it smaller by 1, so the loop runs exactly `n` times. After it, `fast` is `n` nodes ahead of `head` (possibly `nullptr` if `n` is the length).
- `while (fast) {                         // move both until fast falls off the end`: keep going while `fast` points at a real node.
- `fast = fast->next;`: front pointer moves one step.
- `slow = slow->next;`: back pointer moves one step, keeping the same gap.
- `}`: end of the walking loop.
- `ListNode* target = slow->next;         // slow now sits just before the node to remove`: save the node to remove, because we're about to lose the only pointer to it.
- `slow->next = target->next;             // unlink it`: the chain now skips `target`.
- `delete target;                         // free its memory`: give `target`'s memory back.
- `return dummy.next;                     // the (possibly new) head`: if the old head was removed, `dummy.next` was changed to the second node; otherwise it's still `head`. We use `.` (not `->`) because `dummy` is a node, not a pointer.
- `}`: end of the function.
- `};`: end of the class. The semicolon is required after a class in C++.

## 8. Dry run (`1 → 2 → 3 → 4 → 5`, `n = 2`)
`D` is the dummy.

| Step | fast | slow | Note |
|---|---|---|---|
| start | 1 | D | |
| head start 1 | 2 | D | |
| head start 2 | 3 | D | gap of 2 |
| walk | 4 | 1 | |
| walk | 5 | 2 | |
| walk | null | 3 | fast fell off, stop |

`slow` is on 3, so `target = 4`. `3->next` becomes 5. Delete 4.

Result: `1 → 2 → 3 → 5`.

`[1]`, `n = 1`: head start moves `fast` to `null`, the walking loop doesn't run, `slow` is still `D`, `target = 1`, `D.next = null`. We return `null`: the empty list.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (count, then walk) | O(L), two passes | O(1) | walks the list twice, needs a head special case |
| Store nodes in a vector, jump to index | O(L), one pass | O(L) | uses an array of pointers |
| Two pointers + dummy (ours) | O(L), one pass | O(1) | one walk, two pointers, one stack node |

`L` = number of nodes. All are O(L); ours does the least work and uses no heap memory.

## 10. Tricky parts
- **Removing the head** (`n` equals the length). Without the dummy, `slow` would need to stand before the head, which doesn't exist. The dummy fixes that.
- **Start `slow` on the dummy, `fast` on the head.** That one-node offset is what makes `slow` stop *before* the target rather than *on* it.
- **Return `dummy.next`, not `head`.** `head` may be the node we just deleted.
- **Save `target` before unlinking**, or you have no way to `delete` it.

## 11. Common mistakes
- Returning `head` after removing the head: you return a deleted node.
- Moving `fast` `n + 1` times while also starting `slow` on the dummy: off by one, you remove the wrong node.
- Writing `ListNode* dummy = new ListNode(0, head);` and never deleting it: a small leak. A stack node is simpler.
- Using `dummy->next` on a stack node: `dummy` isn't a pointer, so it's `dummy.next`.

## 12. Pattern
**Two pointers on a linked list (fixed gap) + dummy node.**

Other problems that use it:
- 876. Middle of the Linked List (Day 4: two pointers at different speeds)
- 141. Linked List Cycle (Day 3: fast and slow)
- 203. Remove Linked List Elements (Day 7: dummy node)
- 61. Rotate List
- 2095. Delete the Middle Node of a Linked List

## 13. Memory trick
**"Rope of n, dummy at the door."**

Picture two climbers tied together by a rope `n` steps long, with the back climber starting on a little doormat placed before the first step. They walk together. When the front climber steps off the end of the path, the back climber is standing right before the step that has to be removed, and simply steps over it.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I remove the n-th node counting from the end, where n = 1 is the last node, and return the head. Is n always valid?" (Yes here.)
2. **Brute force first:** "Count the length L in one pass, then walk to node L − n − 1 and skip the next one. O(L) time, O(1) space, but two passes and a special case for the head."
3. **Spot the waste:** "I only count the length to know where 'n from the end' is. If I keep a second pointer n steps ahead, the end of the list tells me that directly."
4. **The improvement:** "Use a dummy node before the head. Move fast n steps, then move fast and slow together until fast is null. slow is then just before the target. Unlink it and return dummy.next. One pass, O(1) space."
5. **Edge cases:** a one-node list, removing the head, removing the last node, a two-node list.
6. **Mention memory:** "In C++ I also delete the removed node, and I put the dummy on the stack so it doesn't need deleting."
7. **What interviewers look for:** a correct one-pass solution, the dummy node to avoid special cases, getting the gap exactly right (stop *before* the target), and returning the right head.
