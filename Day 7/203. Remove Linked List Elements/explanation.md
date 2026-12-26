# 203. Remove Linked List Elements (Easy)

## 1. Problem in simple words
You get a linked list (a chain of nodes, each holding a number and a pointer to the next node) and a number `val`. Remove **every** node whose number equals `val`, and return the head (first node) of the list that is left. The head itself might be removed, even several times in a row.

## 2. Example
- `head = [1, 2, 6, 3, 4, 5, 6]`, `val = 6` → `[1, 2, 3, 4, 5]`
- `head = []`, `val = 1` → `[]`
- `head = [7, 7, 7, 7]`, `val = 7` → `[]`

## 3. Brute force
Copy the numbers you want to keep into a vector, then build a brand-new linked list from that vector.

Steps:
- Walk the list; push every number that is not `val` into a vector.
- Build new nodes from the vector, back to front.
- Return the new head.

```cpp
vector<int> keep;
for (ListNode* p = head; p; p = p->next)
    if (p->val != val) keep.push_back(p->val);
ListNode* newHead = nullptr;
for (int i = (int)keep.size() - 1; i >= 0; i--)
    newHead = new ListNode(keep[i], newHead);
return newHead;
```
- `vector<int> keep;`: a list to hold the numbers we want to keep.
- `for (ListNode* p = head; p; p = p->next)`: walk the chain; `p` stops when it becomes `nullptr` (the end).
- `if (p->val != val) keep.push_back(p->val);`: save every number that should stay.
- `ListNode* newHead = nullptr;`: the new list starts empty.
- `for (int i = (int)keep.size() - 1; i >= 0; i--)`: go through the saved numbers from the back. The `(int)` cast matters: `size()` is unsigned, and `0 - 1` on an unsigned number becomes a huge number instead of `-1`.
- `newHead = new ListNode(keep[i], newHead);`: make a node in front of the current list; building back to front keeps the order right.
- `return newHead;`: the new list.

**Why it's slow (and wasteful):** time is O(n), which is fine, but we use O(n) extra memory for the vector **and** O(n) new nodes, while the old nodes are still there. LeetCode's memory chart punishes this.

Analogy: a train has some coaches you don't want. Instead of unhooking them, you write down the coaches you like, build a whole new train in the factory and leave the old train on the track.

## 4. Optimized logic
Unhook the unwanted nodes in place. To unhook a node you need the node **before** it, so that you can make it point past the unwanted one. The head has no node before it, so we put a fake **dummy node** in front of the head. Now every real node, the head too, has a node before it.

Steps:
- Make `dummy` whose `next` is `head`.
- `prev` starts at `dummy`.
- While `prev` has a next node:
  - If that next node holds `val`, skip it: `prev->next = prev->next->next`. Don't move `prev`, because the new next node might also need removing.
  - Otherwise, it is a keeper: move `prev` forward.
- Return `dummy.next`, which is the real head now.

Why this helps:
- **Runtime:** one pass, O(n), each node looked at once.
- **Memory:** O(1) extra. The dummy lives on the stack (a local variable), so there's no `new`, no heap memory and nothing to free.
- **No special case for the head**, so less code and fewer bugs.

Analogy: a railway worker walks along the train holding the coupling of the last good coach. If the next coach is bad, they unhook it and connect directly to the coach after it, then check again. A fake engine at the front means even the first coach has someone holding its coupling.

## 5. Key concepts
- **Linked list:** each node knows only its own value and the next node. You can't jump to the middle; you walk. Analogy: a treasure hunt where each clue tells you where the next clue is.
- **Removing a node = changing the pointer before it:** `prev->next = prev->next->next` makes `prev` jump over the unwanted node, so the chain no longer reaches it. Analogy: in a human chain holding hands, the person before lets go of the unwanted person and grabs the next person's hand.
- **Dummy (sentinel) node:** a fake node placed before the head so the head is treated like any other node. Why it helps: without it, you need a separate loop to remove matching heads first. Analogy: a doorman standing before the first person in a queue, so the first person also has "someone in front".
- **Don't advance after a removal:** after skipping a node, the new `prev->next` hasn't been checked yet. With `[6, 6]`, advancing would skip the second 6. Analogy: after removing a bad apple from a row, check the apple that just slid into its place before moving on.
- **Stack object vs `new`:** `ListNode dummy(0, head);` creates the node as a local variable. It disappears automatically when the function ends, so no memory leak and no heap allocation. `&dummy` gives its address so a pointer can point at it.
- **Arrow `->` vs dot `.`:** use `->` on a pointer (`prev->next`) and `.` on an actual object (`dummy.next`).

## 6. Code
```cpp
class Solution {
public:
    ListNode* removeElements(ListNode* head, int val) {
        ListNode dummy(0, head);                 // fake node before head, so head is not a special case
        ListNode* prev = &dummy;                 // last node we decided to keep
        while (prev->next) {                     // look at the node right after prev
            if (prev->next->val == val)
                prev->next = prev->next->next;   // skip it: unlink the unwanted node
            else
                prev = prev->next;               // keep it and step forward
        }
        return dummy.next;                       // real head (may have changed)
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects; it calls our function on an object of it.
- `public:`: makes the function callable from outside the class.
- `ListNode* removeElements(ListNode* head, int val) {`: takes a pointer to the first node and the value to delete; returns a pointer to the new first node (`ListNode*`).
- `ListNode dummy(0, head);                 // fake node before head, so head is not a special case`: builds a real node on the stack with value 0 and `next` pointing at `head`. Its value is never used.
- `ListNode* prev = &dummy;                 // last node we decided to keep`: `&dummy` is the address of the dummy, so `prev` points at it. `prev` always stands on a node that stays in the list.
- `while (prev->next) {                     // look at the node right after prev`: keep going while there is a node after `prev`. A pointer is "true" when it's not `nullptr`.
- `if (prev->next->val == val)`: does the next node hold the value we must remove?
- `prev->next = prev->next->next;   // skip it: unlink the unwanted node`: point `prev` past it. `prev` doesn't move, so the new next node gets checked in the next round.
- `else`: the next node is a keeper.
- `prev = prev->next;               // keep it and step forward`: step onto it.
- `}`: end of the loop.
- `return dummy.next;                       // real head (may have changed)`: the node after the dummy is the real start. If the old head was removed, this is the new head; if everything was removed, it's `nullptr`.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`head = [1, 2, 6, 3, 6]`, `val = 6`)
`D` is the dummy. `prev` is shown in brackets.

| Step | List seen from D | prev | prev->next | Action |
|---|---|---|---|---|
| 1 | D → 1 → 2 → 6 → 3 → 6 | [D] | 1 | keep, prev → 1 |
| 2 | D → 1 → 2 → 6 → 3 → 6 | [1] | 2 | keep, prev → 2 |
| 3 | D → 1 → 2 → 6 → 3 → 6 | [2] | 6 | remove: 2 now points to 3 |
| 4 | D → 1 → 2 → 3 → 6 | [2] | 3 | keep, prev → 3 |
| 5 | D → 1 → 2 → 3 → 6 | [3] | 6 | remove: 3 now points to nothing |
| 6 | D → 1 → 2 → 3 | [3] | nullptr | loop ends |

Return `dummy.next` = `1 → 2 → 3`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (copy and rebuild) | O(n) | O(n) | a vector plus a whole new list |
| Optimized (dummy + unlink) | O(n) | O(1) | one pass, one stack node, one pointer |

No trade-off: in-place unlinking is just as fast and uses far less memory.

## 10. Tricky parts
- **Head removal, many times:** `[7, 7, 7, 7]` must become empty. The dummy handles it without extra code.
- **Two matches in a row:** `[1, 6, 6, 2]`. Not moving `prev` after a removal is what catches the second 6.
- **Empty list:** `head = nullptr`, the loop never runs, we return `nullptr`.
- **Deleting nodes:** in real code you might `delete` the removed node. LeetCode doesn't need it, and the nodes belong to LeetCode's test harness, so we just unlink.

## 11. Common mistakes
- Moving `prev` forward after a removal, which skips checking the next node.
- Forgetting the head case without a dummy, then returning the old head that should have been removed.
- Writing `while (prev)` and then reading `prev->next->val` when `prev->next` is `nullptr`: crash.
- Creating the dummy with `new` and returning `dummy` instead of `dummy->next`.

## 12. Pattern
**Dummy node + "look one ahead" pointer for linked-list edits.** Same dummy trick as Day 3's 21. Merge Two Sorted Lists.

Other problems that use it:
- 83. Remove Duplicates from Sorted List
- 82. Remove Duplicates from Sorted List II
- 19. Remove Nth Node From End of List
- 2. Add Two Numbers
- 86. Partition List

## 13. Memory trick
**"Stand behind, look ahead, snip."**

Picture yourself on a railway platform standing on the last good coach, looking at the coupling in front. Bad coach? Snip, couple to the one after, look again. Good coach? Step onto it. A cardboard engine at the very front lets you stand behind the first coach too.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Remove all nodes with value `val` and return the new head. The head itself may be removed, and the list can be empty. Should I free the removed nodes?" (On LeetCode, not needed.)
2. **Brute force:** "I could copy the keepers into an array and rebuild: O(n) time but O(n) extra space."
3. **Spot the waste:** "I don't need new nodes; I can relink the old ones. To remove a node I need its previous node, and the head has none."
4. **The improvement:** "So I add a dummy node before the head and walk with `prev`, always looking at `prev->next`. Match: skip it and don't move. No match: move. O(n) time, O(1) space."
5. **Edge cases:** "Empty list, all nodes removed, consecutive matches, match at the end."
6. **What interviewers look for:** clean pointer handling with no null crashes, using a dummy instead of messy head special cases, and knowing why you don't advance after a removal. A strong follow-up: "There's also a recursive version: `head->next = removeElements(head->next, val); return head->val == val ? head->next : head;`, but it uses O(n) stack space, so the loop is better for memory."
