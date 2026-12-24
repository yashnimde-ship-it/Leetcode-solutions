# 234. Palindrome Linked List (Easy)

## 1. Problem in simple words
You get the `head` (first node) of a singly linked list. Return `true` if the values read the same forwards and backwards (a **palindrome**), and `false` otherwise. The follow-up asks for O(n) time and O(1) extra memory.

## 2. Example
- `1 → 2 → 2 → 1` → `true` (backwards it's also 1, 2, 2, 1).
- `1 → 2` → `false` (backwards it's 2, 1).
- `1 → 2 → 1` → `true` (odd length: the middle 2 doesn't need a partner).

## 3. Brute force
Copy all the values into a `vector`, then check the vector with two pointers from both ends (like Day 2's 125. Valid Palindrome).

Steps:
- Walk the list and push each value into `vals`.
- Put `i` at the start and `j` at the end of `vals`.
- While `i < j`: if `vals[i] != vals[j]`, return `false`; otherwise move both inward.
- If no mismatch, return `true`.

```cpp
vector<int> vals;
for (ListNode* p = head; p; p = p->next) vals.push_back(p->val);
for (int i = 0, j = (int)vals.size() - 1; i < j; i++, j--)
    if (vals[i] != vals[j]) return false;
return true;
```
- `vector<int> vals;`: an empty list to hold copies of the values.
- `for (ListNode* p = head; p; p = p->next) vals.push_back(p->val);`: `p` starts at the head and moves to the next node until it becomes `nullptr`. Each node's value is copied into `vals`.
- `for (int i = 0, j = (int)vals.size() - 1; i < j; i++, j--)`: `i` starts at the front, `j` at the back; after each check they step toward each other. `(int)` turns the unsigned size into a normal int so `size() - 1` can't wrap around.
- `if (vals[i] != vals[j]) return false;`: any mismatched pair means it's not a palindrome.
- `return true;`: every pair matched.

**Why it's not good enough:** the time is O(n), which is fine, but it copies the whole list, so O(n) extra memory. The follow-up wants O(1) memory, and LeetCode's memory chart rewards that. The vector also grows by doubling, so it can briefly need even more space while it copies itself.

Analogy: to check whether a long train's coaches read the same from both ends, you photograph every coach and lay all the photos on the platform. It works, but you need a whole platform of photos.

## 4. Optimized logic
**Find the middle, reverse the second half, then walk both halves together.** We reuse two tricks you've already learned: the middle node with slow/fast pointers (Day 4's 876) and reversing a list (Day 2's 206).

Steps:
- **Find the middle:** `slow` moves 1 step and `fast` moves 2 steps. When `fast` reaches the end, `slow` is at the middle. (For even length, `slow` stops at the start of the second half; for odd length, at the exact middle node.)
- **Reverse from `slow` to the end:** use the usual `prev / slow / nxt` reversal. Now `prev` is the head of the reversed second half.
- **Compare:** walk `a` from `head` and `b` from `prev` at the same time. If any values differ, return `false`.
- Stop when `b` reaches the end. The reversed half is never longer than the first half, so `a` never runs out first.
- If all matched, return `true`.

Why this helps:
- **Memory:** only a few pointers, so O(1) extra space. No copy of the values at all.
- **Runtime:** three walks of about n/2 nodes each (find middle, reverse, compare), so O(n) total, the same order as the brute force but with no memory allocation, which is often faster in practice.
- **Comparing only until `b` ends:** we check exactly n/2 pairs, never more.

Analogy: a train with coaches that should read the same from both ends. Instead of photographing them all, you walk to the middle of the train, turn the back half around so it faces you, then you and a friend walk both halves side by side, checking that each pair of coaches matches.

## 5. Key concepts
- **Slow and fast pointers:** two pointers moving at speeds 1 and 2. When the fast one finishes, the slow one has done half the distance, so it's at the middle. Analogy: two friends start running on a track; when the faster one (twice the speed) finishes, the slower one is exactly halfway.
- **Reversing a linked list in place:** change each node's `next` to point backwards, one node at a time, keeping `prev` (the already-reversed part) and `nxt` (so we don't lose the rest). Analogy: turning a line of people around one by one, each person now facing the one who was behind them.
- **Palindrome check with two ends:** a palindrome's first half equals its second half read backwards. Reversing the second half lets us read "backwards" while still moving forwards. Analogy: holding a word up to a mirror.
- **`nullptr`:** the "no node here" value. A loop like `while (slow)` keeps going while `slow` is not `nullptr`.
- **`->`:** used to reach a field through a pointer. `fast->next` means "the `next` field of the node `fast` points to".
- **Odd length:** the middle node ends up as the last node of the reversed half, and it gets compared with itself (the first half still links to it). That's harmless: a value always equals itself.

## 6. Code
```cpp
class Solution {
public:
    bool isPalindrome(ListNode* head) {
        ListNode *slow = head, *fast = head;
        while (fast && fast->next) {         // fast moves 2, slow moves 1: slow stops at the middle
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* prev = nullptr;            // reverse the second half, starting at slow
        while (slow) {
            ListNode* nxt = slow->next;
            slow->next = prev;
            prev = slow;
            slow = nxt;
        }
        for (ListNode *a = head, *b = prev; b; a = a->next, b = b->next) {
            if (a->val != b->val) return false;  // compare first half with reversed second half
        }
        return true;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes our function callable by LeetCode's tester.
- `bool isPalindrome(ListNode* head) {`: returns `true` or `false`. `head` is a pointer to the first node. `ListNode` is LeetCode's node type with `val` and `next`.
- `ListNode *slow = head, *fast = head;`: two pointers, both starting at the head. The `*` must be written before each name; `ListNode* slow, fast;` would make `fast` a node, not a pointer.
- `while (fast && fast->next) {`: keep going while `fast` can take two more steps. Checking `fast` first stops us from reading `->next` of a `nullptr`, which would crash.
- `slow = slow->next;`: slow takes one step.
- `fast = fast->next->next;`: fast takes two steps.
- `}`: end of the loop. Now `slow` is at the middle (or the start of the second half).
- `ListNode* prev = nullptr;            // reverse the second half, starting at slow`: `prev` will be the head of the reversed part. It starts as `nullptr` because the new last node must point to nothing.
- `while (slow) {`: reverse until we've passed the last node.
- `ListNode* nxt = slow->next;`: remember the next node before we change `slow->next`, so we don't lose the rest of the list.
- `slow->next = prev;`: point the current node backwards.
- `prev = slow;`: the reversed part now starts at this node.
- `slow = nxt;`: move on to the remembered next node.
- `}`: end of the reversal. `prev` is now the head of the reversed second half.
- `for (ListNode *a = head, *b = prev; b; a = a->next, b = b->next) {`: `a` walks the first half from the head, `b` walks the reversed second half. The loop runs while `b` is not `nullptr`, and after each step both move one node forward.
- `if (a->val != b->val) return false;`: a mismatched pair means it's not a palindrome, so we can stop early.
- `}`: end of the comparison loop.
- `return true;`: every pair matched.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`1 → 2 → 2 → 1`)
Call the nodes A(1), B(2), C(2), D(1).

**Find the middle**

| Step | slow | fast | Reason |
|---|---|---|---|
| start | A | A | |
| 1 | B | C | fast and fast->next exist |
| 2 | C | null (past D) | C and D exist, so fast jumps 2 |
| stop | C | null | fast is null |

**Reverse from C**

| Step | slow | nxt | Change | prev after |
|---|---|---|---|---|
| 1 | C | D | C->next = null | C |
| 2 | D | null | D->next = C | D |
| stop | null | | | D |

Reversed half: `D(1) → C(2) → null`. First half is still `A(1) → B(2) → C(2)`.

**Compare**

| a | b | a->val | b->val | Same? |
|---|---|---|---|---|
| A | D | 1 | 1 | yes |
| B | C | 2 | 2 | yes |
| C | null | | | b is null, stop |

Return `true`.

For `1 → 2 → 1` (odd): slow stops at the middle 2, the reversed half is `1 → 2`, and we compare 1 with 1, then 2 with itself. Return `true`.

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (copy to vector) | O(n) | O(n) | one copy of every value |
| Optimized (reverse second half) | O(n) | O(1) | three short walks, a few pointers |

The trade-off: the optimized version changes the list (the second half stays reversed). LeetCode doesn't check the list afterwards, so that's fine here. In real code, you'd reverse it back before returning, which costs one more O(n/2) walk and still O(1) memory.

## 10. Tricky parts
- **Even vs odd length:** with this `while (fast && fast->next)` loop, `slow` lands at the start of the second half for even length and at the true middle for odd length. Both work with the comparison loop.
- **Loop until `b` ends, not `a`:** after the reversal, the first half still links into the middle node, so `a` has more nodes to walk than `b`. Stopping on `b` checks exactly the right number of pairs.
- **The list is changed:** mention this in an interview, and offer to restore it.

## 11. Common mistakes
- Writing `while (fast->next && fast)`: the order matters. If `fast` is `nullptr`, `fast->next` crashes before the second check runs.
- Losing the rest of the list during reversal by setting `slow->next = prev` before saving `nxt`.
- Using recursion to compare from the back. It looks clever, but the call stack uses O(n) memory, so it doesn't meet the follow-up.
- Comparing until `a` is `nullptr`, which walks past the middle and can compare the wrong nodes.

## 12. Pattern
**Linked list combo: slow/fast pointers + in-place reversal.** Many linked-list problems are just these two building blocks glued together.

Other problems that use it:
- 876. Middle of the Linked List (the first half of this trick)
- 206. Reverse Linked List (the second half of this trick)
- 143. Reorder List (middle + reverse + merge)
- 2130. Maximum Twin Sum of a Linked List (middle + reverse + pair up)
- 141. Linked List Cycle (slow/fast)

## 13. Memory trick
**"Find the middle, flip the tail, walk in pairs."**

Picture a long train standing in a station. You walk to the middle coach, unhook the back half, and turn it around on a turntable so its last coach faces you. Now two inspectors walk side by side, one along the front half and one along the turned-around back half, checking that each pair of coaches has the same number painted on it.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need to say whether the list's values read the same both ways. Is the list non-empty? Can I modify it?" (It has at least one node; ask about modifying, and offer to restore.)
2. **Brute force:** "Copy the values into an array and check from both ends. O(n) time, O(n) space."
3. **Spot the waste:** "The array is only there because I can't walk a singly linked list backwards. If I reverse the second half in place, I can walk it 'backwards' going forwards, with no copy."
4. **The improvement:** "Slow/fast pointers find the middle in one pass. I reverse from the middle to the end. Then I compare the first half with the reversed half. O(n) time, O(1) space."
5. **Edge cases:** "One node: the middle is the head, the reversed half is one node, and it matches itself. Two nodes like 1 → 2: compare 1 with 2, return false. Odd length: the middle node is compared with itself, which is fine."
6. **What interviewers look for:** that you break the problem into known pieces (middle + reverse) and say so; that you handle the null checks in the right order; and that you mention the side effect. A strong closing line: "This leaves the second half reversed. If the caller needs the list intact, I'd reverse it back after comparing, which keeps O(1) space."
