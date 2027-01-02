# 2. Add Two Numbers (Medium)

## 1. Problem in simple words
You get two linked lists, `l1` and `l2`. Each one stores a non-negative number, **one digit per node, in reverse order**: the first node is the ones digit, the next is the tens digit, and so on. Add the two numbers and return the sum as a linked list in the same reverse format.

Each list has 1 to 100 nodes, digits are 0 to 9, and there are no leading zeros except the number 0 itself. 100 digits won't fit in any C++ number type, so you add digit by digit, exactly like 66. Plus One from today, but with two numbers.

The reverse order is a gift: school addition starts from the ones digit, and that's the first node.

## 2. Example
```
l1 = 2 → 4 → 3        (the number 342)
l2 = 5 → 6 → 4        (the number 465)
sum = 7 → 0 → 8       (807, because 342 + 465 = 807)

l1 = 0, l2 = 0        → 0
l1 = 9 → 9 → 9 → 9 → 9 → 9 → 9,  l2 = 9 → 9 → 9 → 9
                      → 8 → 9 → 9 → 9 → 0 → 0 → 0 → 1
```

## 3. Brute force
A first idea: turn both lists into numbers, add them, and turn the sum back into a list.

```cpp
ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
    long long a = 0, b = 0, p = 1;
    for (ListNode* x = l1; x; x = x->next, p *= 10) a += x->val * p;
    p = 1;
    for (ListNode* x = l2; x; x = x->next, p *= 10) b += x->val * p;
    long long s = a + b;
    ListNode dummy;
    ListNode* t = &dummy;
    do { t->next = new ListNode(s % 10); t = t->next; s /= 10; } while (s);
    return dummy.next;
}
```
- `ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {`: takes both lists, returns the sum list.
- `long long a = 0, b = 0, p = 1;`: `a` and `b` will hold the two numbers; `p` is the place value (1, 10, 100, …).
- `for (ListNode* x = l1; x; x = x->next, p *= 10) a += x->val * p;`: walk `l1`; each digit is worth `digit × place value`; after each node, the place value grows 10 times.
- `p = 1;`: reset the place value for the second list.
- `for (ListNode* x = l2; x; x = x->next, p *= 10) b += x->val * p;`: the same for `l2`.
- `long long s = a + b;`: the sum as a normal number.
- `ListNode dummy;`: a fake first node, so adding the first real node needs no special case.
- `ListNode* t = &dummy;`: `t` points at the last node built so far.
- `do { t->next = new ListNode(s % 10); t = t->next; s /= 10; } while (s);`: peel off the ones digit (`% 10`), make a node for it, then drop that digit (`/= 10`). `do … while` runs at least once, so a sum of 0 still gives one node.
- `return dummy.next;`: the real list starts after the fake node.
- `}`: end of the function.

**Why it fails:** it's not even correct for this problem. A `long long` holds about 19 digits; the lists can have 100. Bigger inputs **overflow** and give garbage. It also creates a brand new list.

Analogy: adding two phone numbers by typing them into a calculator that only shows 10 digits: the answer gets cut off.

## 4. Optimized logic
Do school addition, one column at a time, walking both lists together from the first node (the ones digit):
1. `sum = digit from l1 + digit from l2 + carry` (a missing digit counts as 0).
2. The digit that stays is `sum % 10`; the new carry is `sum / 10` (0 or 1).
3. Move both lists forward and repeat until both run out.
4. If a carry of 1 is left at the end, add one more node with 1.

**Memory trick for LeetCode's memory ranking:** instead of creating a new node for every digit, **reuse the input's nodes**. Write each result digit into `l1`'s node. If `l1` ends before `l2`, attach `l2`'s remaining nodes to the end of the answer and keep writing into them. The only `new` node ever made is the final carry node, when there is one.

Why this is better:
- **Correctness:** works for any length, no overflow, because no number ever goes above 19 (9 + 9 + 1).
- **Runtime:** one pass over the longer list, O(max(m, n)). No `new` for each digit, which is a slow call to the memory allocator.
- **Memory:** O(1) extra, instead of a new list of up to 101 nodes.

Analogy: adding two long numbers on paper. Instead of copying the answer onto a fresh sheet, you write each answer digit over the top number's digit with a pen. When the top number runs out of digits, you carry on writing over the bottom number's digits. You only need a new box for a final carry.

## 5. Key concepts
- **Carry:** when a column adds up to 10 or more, keep the last digit and pass 1 to the next column. *Why it helps here:* that's exactly how addition works, and the carry is never more than 1. *Analogy:* ten ₹1 coins get swapped for one ₹10 coin that moves to the next pile.
- **Reverse order = ones digit first:** the list starts where addition starts. *Why it helps here:* no reversing needed; we just walk forward. *Analogy:* a receipt printed with the smallest amounts first, so you can add as you read.
- **Treating a missing digit as 0:** `(l2 ? l2->val : 0)`. *Why it helps here:* lists can have different lengths; 342 + 5 is 342 + 005. *Analogy:* padding the shorter number with zeros on paper.
- **`%` and `/` to split a number:** `17 % 10 = 7`, `17 / 10 = 1`. *Why it helps here:* they give the digit to keep and the carry in one go. *Analogy:* splitting ₹17 into a ₹10 note and ₹7 in coins.
- **Reusing nodes (in place):** overwrite values and relink `next` instead of allocating. *Why it helps here:* LeetCode's memory ranking rewards it, and it saves many `new` calls. *Analogy:* reusing a whiteboard instead of buying new paper.
- **`prev` pointer:** remembers the last node of the answer. *Why it helps here:* we need it to attach `l2`'s leftover nodes and the final carry node. *Analogy:* holding the end of a rope so you can tie another piece on.

## 6. Code
```cpp
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* head = l1;                          // the answer reuses l1's nodes
        ListNode* prev = nullptr;                     // last node of the answer so far
        int carry = 0;
        while (l1 || l2) {
            if (!l1) {                                // l1 ran out: carry on over l2's nodes
                prev->next = l2;
                l1 = l2;
                l2 = nullptr;
            }
            int sum = l1->val + carry + (l2 ? l2->val : 0);
            l1->val = sum % 10;                       // the digit that stays here
            carry = sum / 10;                         // the 1 (or 0) that moves on
            prev = l1;
            l1 = l1->next;
            if (l2) l2 = l2->next;
        }
        if (carry) prev->next = new ListNode(1);      // e.g. 5 + 5 = 10 needs one extra node
        return head;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode expects a class named `Solution`.
- `public:`: makes the function callable from LeetCode's test code.
- `ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {`: takes pointers to the first nodes of both lists and returns a pointer to the first node of the sum. Both lists have at least one node.
- `ListNode* head = l1;                          // the answer reuses l1's nodes`: the answer will start at `l1`'s first node, so remember it before `l1` moves.
- `ListNode* prev = nullptr;                     // last node of the answer so far`: nothing written yet; it's set after the first column.
- `int carry = 0;`: no carry before the first column.
- `while (l1 || l2) {`: keep adding while at least one list still has digits.
- `if (!l1) {                                // l1 ran out: carry on over l2's nodes`: `l1` has ended but `l2` hasn't (`l2` is longer).
- `prev->next = l2;`: hook `l2`'s remaining nodes onto the end of the answer. `prev` can't be `nullptr` here, because `l1` had at least one node, so at least one column was done.
- `l1 = l2;`: from now on, write the answer into these nodes, using the same `l1` pointer as before.
- `l2 = nullptr;`: `l2`'s digits now live under `l1`, so the "second number" has nothing more to add.
- `}`: end of the switch-over.
- `int sum = l1->val + carry + (l2 ? l2->val : 0);`: this column's total. `(l2 ? l2->val : 0)` is a short if/else: `l2`'s digit if it exists, else 0. The total is at most 9 + 9 + 1 = 19.
- `l1->val = sum % 10;                       // the digit that stays here`: overwrite this node's digit with the answer digit (the remainder after dividing by 10).
- `carry = sum / 10;                         // the 1 (or 0) that moves on`: integer division: 1 if the column reached 10 or more, else 0.
- `prev = l1;`: this node is now the last node of the answer.
- `l1 = l1->next;`: move to the next digit of the answer chain.
- `if (l2) l2 = l2->next;`: move the second number forward too, if it still has digits.
- `}`: end of the loop.
- `if (carry) prev->next = new ListNode(1);      // e.g. 5 + 5 = 10 needs one extra node`: a leftover carry is a new top digit, always 1. This is the only `new` in the function.
- `return head;`: the answer starts at `l1`'s original first node.
- `}`: end of the function.
- `};`: end of the class; the `;` is required.

## 8. Dry run
`l1 = 2 → 4 → 3`, `l2 = 5 → 6 → 4`.

| Column | l1 digit | l2 digit | carry in | sum | written | carry out | answer so far |
|---|---|---|---|---|---|---|---|
| 1 (ones) | 2 | 5 | 0 | 7 | 7 | 0 | 7 |
| 2 (tens) | 4 | 6 | 0 | 10 | 0 | 1 | 7 → 0 |
| 3 (hundreds) | 3 | 4 | 1 | 8 | 8 | 0 | 7 → 0 → 8 |

Both lists end, carry is 0, so no new node. Answer `7 → 0 → 8` (807), made entirely from `l1`'s three nodes.

A different-length case, `l1 = 9 → 9`, `l2 = 1 → 0 → 9`: column 1: 9+1 = 10 → write 0, carry 1. Column 2: 9+0+1 = 10 → write 0, carry 1. Now `l1` is empty, so `l2`'s last node (9) is attached and becomes `l1`. Column 3: 9+1 = 10 → write 0, carry 1. Loop ends; carry 1 makes a new node. Answer `0 → 0 → 0 → 1` = 1000 = 99 + 901 ✓

## 9. Complexity
- **Brute force:** time O(m + n), space O(max(m, n)) for the new list, **and wrong** for numbers over about 19 digits.
- **Optimized:** time O(max(m, n)), one step per column; space O(1) extra: only a few pointers and at most one new node.
- **Trade-off:** reusing nodes **changes the input lists**. LeetCode allows it and it wins on memory. If the caller still needed `l1` and `l2` unchanged, you'd build a new list with a dummy node instead (the same loop, but `tail->next = new ListNode(sum % 10)` each time), which costs O(max(m, n)) extra memory.

## 10. Tricky parts
- **The last carry.** 5 + 5 = 10 needs two nodes, `0 → 1`. Forgetting the final `if (carry)` drops the top digit.
- **Different lengths.** When one list ends, keep going with the other plus the carry (99 + 1 carries all the way up).
- **Switching from `l1` to `l2` needs `prev`.** Without a pointer to the last answer node, you can't hook `l2`'s leftover nodes on.

## 11. Common mistakes
- Converting to `int` or `long long`: overflows for long lists.
- Writing `while (l1 && l2)`: stops when the shorter list ends and loses the rest of the longer one.
- Forgetting to treat a missing digit as 0 and reading `l2->val` when `l2` is `nullptr`: crash.
- Reversing the lists first, thinking the most significant digit is first: here the **ones digit is first**. (The other version is 445. Add Two Numbers II.)

## 12. Pattern
**Digit-by-digit addition with a carry**, walking **two linked lists in step**.

Other problems with it: 66. Plus One (today), 67. Add Binary, 415. Add Strings, 445. Add Two Numbers II (most significant digit first, use stacks or reverse), 21. Merge Two Sorted Lists (the "walk two lists together" part), 369. Plus One Linked List.

## 13. Memory trick
**"Ones first, add down the line, carry the one, don't drop the last one."**

Picture two trains of digit carriages side by side, engines at the ones digit. You walk along both, adding each pair of carriages and painting the answer on the top train's carriage. A sum of 10 or more sends a little "1" running to the next pair. If the top train ends, you keep painting on the bottom train. If the little "1" is still running at the very end, it gets its own new carriage.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Digits are stored in reverse, ones digit first, up to 100 digits each. I return the sum in the same format. Can I modify the input lists?" Saying "100 digits won't fit in a `long long`" early shows you saw the trap.
2. **Brute force:** "Convert to numbers, add, convert back. That overflows, so it doesn't work here."
3. **Spot the idea:** "Reverse order means the lists start at the ones digit, which is where school addition starts."
4. **The improvement:** "Walk both lists together with a carry: digit = sum % 10, carry = sum / 10, a missing digit is 0, and a final carry becomes a new node. O(max(m, n)) time. With a new list it's O(max(m, n)) space; reusing the input nodes makes it O(1) extra."
5. **Edge cases:** different lengths, a final carry (5 + 5), long carry chains (999 + 1), both numbers 0.
6. **What interviewers look for:** the carry logic, handling unequal lengths and the final carry, clean pointer code (a dummy node is the usual clean way to build a new list), and saying clearly whether you modify the input. Offer both versions and explain the trade-off; then mention 445 for digits stored most-significant first.
