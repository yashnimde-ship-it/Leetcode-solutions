# 83. Remove Duplicates from Sorted List (Easy)

## 1. Problem in simple words
You get the `head` of a linked list whose values are **sorted** from small to large. Some values repeat. Remove the extra copies so that each value appears **only once**, and return the list (still sorted).

The list has 0 to 300 nodes with values between -100 and 100. Because the list is sorted, all copies of a value sit **right next to each other**. That one fact makes the problem easy.

This is the linked-list cousin of 26. Remove Duplicates from Sorted Array (Day 5), and it uses the same "change `next` to skip a node" move as 203. Remove Linked List Elements (Day 7).

## 2. Example
```
1 → 1 → 2           →  1 → 2
1 → 1 → 2 → 3 → 3   →  1 → 2 → 3
7 → 7 → 7           →  7
(empty)             →  (empty)
```

## 3. Brute force
A first idea: forget that the list is sorted. Keep a set of values already seen and build a brand new list from the values that are new.

Steps:
- Make an empty set `seen` and a new empty list.
- Walk the old list. For each value not in `seen`, add it to `seen` and add a new node with that value to the new list.
- Return the new list.

```cpp
ListNode* deleteDuplicates(ListNode* head) {
    unordered_set<int> seen;
    ListNode dummy;
    ListNode* tail = &dummy;
    for (ListNode* p = head; p; p = p->next) {
        if (seen.count(p->val)) continue;
        seen.insert(p->val);
        tail->next = new ListNode(p->val);
        tail = tail->next;
    }
    return dummy.next;
}
```
- `ListNode* deleteDuplicates(ListNode* head) {`: takes the first node, returns the first node of the answer.
- `unordered_set<int> seen;`: a hash set that remembers which values we've already kept.
- `ListNode dummy;`: a fake node on the stack so we never need a special case for "the new list is empty".
- `ListNode* tail = &dummy;`: `&dummy` is the address of `dummy`; `tail` always points at the last node of the new list.
- `for (ListNode* p = head; p; p = p->next) {`: walk the old list; the loop stops when `p` becomes `nullptr`.
- `if (seen.count(p->val)) continue;`: `count` is 1 if the value is already in the set, so skip it.
- `seen.insert(p->val);`: remember this value.
- `tail->next = new ListNode(p->val);`: `new` creates a fresh node on the heap and we hang it after `tail`.
- `tail = tail->next;`: the new node is now the last one.
- `}`: end of the loop.
- `return dummy.next;`: the real first node is the one after the fake one.
- `}`: end of the function.

**Why it's wasteful:** it is O(n) time, but it builds a whole second list (up to 300 new nodes) and a hash set, when the answer could be made from the nodes we already have. Hash sets are also slower than a simple comparison, because each lookup computes a hash.

Analogy: your bookshelf is already sorted and has two copies of some books side by side. The brute force buys a new shelf, keeps a list of titles you've placed, and moves one copy of each book across, instead of just pulling out the extra copy standing right next to its twin.

## 4. Optimized logic
Use the sorting. A copy of the current value, if there is one, must be the **very next node**.

- Stand on a node `cur`.
- If the next node has the **same** value, it's a copy: skip it by pointing `cur->next` to the node after it. Stay on `cur`, because the new next node might be another copy.
- If the next node has a **different** value, `cur` is done; move `cur` forward.
- Stop when there is no next node.

Why this is better:
- **Runtime:** one pass, and each step is one integer comparison. No hashing, no `new`.
- **Memory:** O(1) extra. We only move one pointer and rewire `next` links; no new nodes, no set.

Analogy: a queue of people sorted by height. You stand behind each person; if the person right in front of them is exactly the same height, you politely ask that person to step out, and you check again. If not, you move one place forward.

## 5. Key concepts
- **Sorted input means copies are neighbours:** all equal values form one block. *Why it helps here:* we only ever compare a node with the one right after it, never with the whole list. *Analogy:* in a dictionary, all words starting with "ab" are together, so you never search the whole book for them.
- **Skipping a node by rewiring `next`:** `cur->next = cur->next->next;` makes the list jump over one node. *Why it helps here:* that removes a copy in one step, with no shifting and no copying. *Analogy:* a train where you uncouple one carriage and hook the one behind it straight to the one in front.
- **Stay in place after a removal:** after skipping, don't move `cur`. *Why it helps here:* there might be three or more copies in a row (`7 → 7 → 7`), and we need to check the new neighbour too. *Analogy:* after one duplicate book is pulled out, you look at the next book before walking on.
- **Loop guard `cur && cur->next`:** both pointers must exist before we read `cur->next->val`. *Why it helps here:* it handles the empty list and the end of the list without a crash. *Analogy:* check there is a next step before putting your foot down.
- **In-place (O(1) extra memory):** change the existing structure instead of building a new one. *Why it helps here:* LeetCode's memory ranking rewards not allocating. *Analogy:* tidying a room by removing things, instead of moving into a new room.

## 6. Code
```cpp
class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode* cur = head;                         // walks the list once
        while (cur && cur->next) {
            if (cur->next->val == cur->val)
                cur->next = cur->next->next;          // same value: skip over the copy
            else
                cur = cur->next;                      // different value: move on
        }
        return head;                                  // the first node never changes
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode expects the solution in a class called `Solution`.
- `public:`: the function below can be called from outside the class.
- `ListNode* deleteDuplicates(ListNode* head) {`: takes a pointer to the first node (`nullptr` for an empty list) and returns a pointer to the first node of the cleaned list.
- `ListNode* cur = head;                         // walks the list once`: a second pointer that moves along the list; `head` itself stays on the first node so we can return it.
- `while (cur && cur->next) {`: keep going while there is a current node **and** a node after it. If either is missing, there's nothing left to compare. `&&` checks the left side first, so `cur->next` is only read when `cur` is not `nullptr`.
- `if (cur->next->val == cur->val)`: is the next node's value the same as the current one? `->` follows a pointer to read a field.
- `cur->next = cur->next->next;          // same value: skip over the copy`: point past the copy. The copy is no longer reachable from the list. `cur` stays where it is, so the next loop checks the new neighbour.
- `else`: the values are different.
- `cur = cur->next;                      // different value: move on`: this value has no more copies, so step forward.
- `}`: end of the loop.
- `return head;                                  // the first node never changes`: the first node is always kept (it's the first of its block), so the answer starts at the same node.
- `}`: end of the function.
- `};`: end of the class; C++ needs the `;`.

## 8. Dry run
List `1 → 1 → 2 → 3 → 3`. `[ ]` marks where `cur` is.

| Step | List | cur | cur->next | Action |
|---|---|---|---|---|
| 1 | [1] → 1 → 2 → 3 → 3 | 1 | 1 | same, skip it |
| 2 | [1] → 2 → 3 → 3 | 1 | 2 | different, move on |
| 3 | 1 → [2] → 3 → 3 | 2 | 3 | different, move on |
| 4 | 1 → 2 → [3] → 3 | 3 | 3 | same, skip it |
| 5 | 1 → 2 → [3] | 3 | nullptr | loop stops |

Answer: `1 → 2 → 3`.

## 9. Complexity
- **Brute force:** time O(n) on average (hash lookups), space O(n) for the set and the new list.
- **Optimized:** time O(n), each node is looked at once; space O(1), only the `cur` pointer.
- **Trade-off:** we don't `delete` the skipped nodes. LeetCode doesn't require it, and freeing them would not lower the peak memory it measures, while it adds a line and a temporary pointer. In your own programs, free them to avoid a memory leak (see Tricky parts).

## 10. Tricky parts
- **Don't move after a skip.** With `7 → 7 → 7`, skipping once leaves `7 → 7`; you must compare again before moving on.
- **The head is never removed.** The first node is always the first of its block, so no dummy node is needed (unlike 203, where the head itself could be removed).
- **Memory leak in real code:** a skipped node still exists in memory. In a real program you'd write `ListNode* dup = cur->next; cur->next = dup->next; delete dup;`.

## 11. Common mistakes
- Writing `while (cur->next)` without checking `cur` first: crashes on an empty list.
- Moving `cur` forward after every skip: leaves one copy when there are three in a row.
- Comparing with a value seen long ago instead of the next node: not needed, because the list is sorted.
- Confusing this with 82. Remove Duplicates from Sorted List II, which removes **all** nodes that had copies (there `1 → 1 → 2` becomes `2`).

## 12. Pattern
**Linked-list in-place pointer rewiring**, using the **sorted means neighbours** idea.

Same ideas elsewhere: 26. Remove Duplicates from Sorted Array (the array version), 203. Remove Linked List Elements, 82. Remove Duplicates from Sorted List II, 80. Remove Duplicates from Sorted Array II, 21. Merge Two Sorted Lists.

## 13. Memory trick
**"Twins stand side by side: unhook the twin, look again."**

Picture a train of carriages sorted by number. When two carriages with the same number stand together, you unhook the second one and couple the rest straight on. Then you look at the new carriage behind before you walk down the train.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "The list is sorted and I keep one copy of each value, returning the same list. Can I change the list in place? Should I free the removed nodes?" Asking about freeing memory shows C++ awareness.
2. **Brute force:** "Without using the sorting, I'd keep a hash set of seen values and build a new list. That's O(n) time and O(n) extra space."
3. **Spot the waste:** "Because it's sorted, a duplicate can only be the next node, so I don't need to remember anything except the current node."
4. **The improvement:** "One pointer `cur`. If `cur->next` has the same value, I skip it and stay; otherwise I move forward. O(n) time, O(1) space."
5. **Edge cases:** empty list, one node, all values the same, no duplicates at all, duplicates at the very end.
6. **What interviewers look for:** the correct loop guard (`cur && cur->next`), staying put after a skip, noticing that the head can't change, and mentioning `delete` for the skipped nodes in production code. A good follow-up to offer: "If you want to remove every value that had duplicates, that's problem 82, and I'd use a dummy node because the head could go."
