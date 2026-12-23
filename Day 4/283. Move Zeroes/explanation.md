# 283. Move Zeroes (Easy)

## 1. Problem in simple words
You get a list of numbers `nums`. Move every `0` to the end of the list, but keep the other numbers in the **same order** they were in. You must change the list itself (**in place**), without making a copy of it.

## 2. Example
- `nums = [0, 1, 0, 3, 12]` → `[1, 3, 12, 0, 0]`. The non-zero numbers 1, 3, 12 keep their order, and the two zeros go to the back.
- `nums = [0]` → `[0]`. Nothing to move.

## 3. Brute force
Build a second list: first copy all the non-zero numbers, then add zeros until it's full, then copy it back.

Steps:
- Make an empty list `keep`.
- Walk through `nums`. Every non-zero number goes into `keep`.
- Add zeros to `keep` until it has as many numbers as `nums`.
- Copy `keep` back into `nums`.

```cpp
vector<int> keep;
for (int x : nums) if (x != 0) keep.push_back(x);
while (keep.size() < nums.size()) keep.push_back(0);
nums = keep;
```
- `vector<int> keep;`: a new empty list that will hold the answer.
- `for (int x : nums) if (x != 0) keep.push_back(x);`: visit each number `x`; if it isn't zero, add it to the back of `keep`. This keeps the original order.
- `while (keep.size() < nums.size()) keep.push_back(0);`: fill the rest with zeros.
- `nums = keep;`: copy the finished list back into `nums`.

**Why it's not good enough:** the time is fine (O(n)), but it uses a whole second list of size `n`, so O(n) extra memory. The problem asks you to work in place, and LeetCode's memory chart punishes the extra list. It also copies every number twice.

Analogy: to tidy a bookshelf, you take every book off, put them on the floor in order, then put them all back. It works, but you needed a whole floor's worth of space.

## 4. Optimized logic
**Two pointers: a "reader" that looks at every number and a "writer" that marks where the next non-zero number belongs.**

Steps:
- `write` starts at 0. It is the first slot that should get a non-zero number.
- Walk `i` from left to right through the list.
- When `nums[i]` is not zero, swap it with `nums[write]`, then move `write` one step right.
- When `nums[i]` is zero, do nothing: just keep reading.
- At the end, every non-zero number is packed at the front in order, and all the zeros were pushed behind them by the swaps.

Why this helps:
- **Memory:** no second list. Only two integers, so O(1) extra space. That's the best possible for LeetCode's memory chart.
- **Runtime:** one pass over the list, O(n).
- **Swap instead of "copy, then fill with zeros":** another common in-place version first copies non-zeros forward and then writes zeros at the end. That makes a second loop. The swap does both jobs in one pass.
- **`if (i != write)`:** when there are no zeros yet, `i` and `write` point at the same slot, and swapping a number with itself is wasted work. Skipping it means a list with no zeros is never written to at all.

Analogy: people in a queue where some spots are empty chairs (zeros). You walk down the line. Every time you meet a person, you ask them to step forward into the first empty chair at the front (the `write` spot), and their old seat becomes empty. In the end, all the people are together at the front, still in their original order, and the empty chairs are at the back.

## 5. Key concepts
- **In place:** changing the given list directly instead of building a new one. It saves memory. Analogy: rearranging furniture inside the room instead of moving it all out to the garden first.
- **Two pointers (reader and writer):** `i` reads every number; `write` only moves when a number is kept. The writer can never be ahead of the reader, so we never overwrite something we haven't read. Analogy: a teacher (reader) checking homework, and a helper (writer) stacking only the finished ones in a neat pile.
- **Stable order:** "stable" means the kept items stay in their original order. Because we visit numbers left to right and place each one at the next free slot, the order can't change. Analogy: people leaving a bus one by one keep the same order they had in their seats.
- **`swap`:** a standard function that exchanges two values. `swap(a, b)` makes `a` hold `b`'s old value and `b` hold `a`'s. Here it moves the number forward and the zero back in a single step.
- **Pass by reference (`vector<int>&`):** the `&` means the function works on LeetCode's own list, not a copy. That is what makes the change "in place" and visible to LeetCode.

## 6. Code
```cpp
class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int write = 0;                               // next slot for a non-zero number
        for (int i = 0; i < (int)nums.size(); i++) {
            if (nums[i] != 0) {                      // found a number to keep
                if (i != write) swap(nums[i], nums[write]); // move it forward, zero goes back
                write++;                             // next keeper goes one slot later
            }
        }
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects. It makes an object of this class and calls our function.
- `public:`: lets LeetCode's tester call the function. Without it, the function would be private and the code wouldn't compile against LeetCode's tester.
- `void moveZeroes(vector<int>& nums) {`: our function. `void` means it returns nothing; the answer is the changed list itself. `&` means we change LeetCode's real list, not a copy.
- `int write = 0;`: the slot where the next non-zero number should go. At the start that's the very first slot.
- `for (int i = 0; i < (int)nums.size(); i++) {`: `i` visits every index from left to right. `nums.size()` gives an unsigned number, so `(int)` turns it into a normal integer to compare cleanly with `i`.
- `if (nums[i] != 0) {`: we only act on numbers we want to keep.
- `if (i != write) swap(nums[i], nums[write]);`: if the number isn't already in its right slot, swap it into the `write` slot. The value that was at `write` is always a zero here (any non-zero before `i` was already placed), so the zero moves back to `i`.
- `write++;`: the `write` slot is now filled, so the next keeper goes one slot to the right.
- `}`: end of the `if (nums[i] != 0)` block.
- `}`: end of the `for` loop.
- `}`: end of the function. Nothing to return because it's `void`.
- `};`: end of the class. A C++ class always ends with `};`.

## 8. Dry run (`nums = [0, 1, 0, 3, 12]`)
| i | nums[i] | Action | write after | nums after |
|---|---|---|---|---|
| start | | | 0 | [0, 1, 0, 3, 12] |
| 0 | 0 | zero, skip | 0 | [0, 1, 0, 3, 12] |
| 1 | 1 | swap nums[1] and nums[0] | 1 | [1, 0, 0, 3, 12] |
| 2 | 0 | zero, skip | 1 | [1, 0, 0, 3, 12] |
| 3 | 3 | swap nums[3] and nums[1] | 2 | [1, 3, 0, 0, 12] |
| 4 | 12 | swap nums[4] and nums[2] | 3 | [1, 3, 12, 0, 0] |

Final: `[1, 3, 12, 0, 0]`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force | O(n) | O(n) | one pass, but a whole second list |
| Optimized | O(n) | O(1) | one pass, only two integers |

No trade-off here: the two-pointer version is at least as fast and uses far less memory.

## 10. Tricky parts
- **Keeping order:** you can't just swap zeros with the last element. That would mix up the order of the non-zero numbers.
- **Why the swapped-back value is always 0:** everything between `write` and `i - 1` is a zero, because every non-zero there was already moved forward. So the swap only ever pushes a zero backwards.
- **No zeros at all:** `i` and `write` move together, and the `if (i != write)` check means nothing gets written.

## 11. Common mistakes
- Using `nums.erase()` on each zero and `push_back(0)`. Every erase shifts the whole rest of the list, so it becomes O(n²).
- Creating a new list and returning it. The function is `void`; LeetCode checks the original `nums`.
- Forgetting `&` in the parameter. Then you'd change a copy and LeetCode would see the list unchanged.
- Moving `write` for zeros too. `write` must only move when a number is kept.

## 12. Pattern
**Two pointers, same direction (read and write / "partition in place").** One pointer scans, the other marks where the next "good" item goes.

Other problems that use it:
- 26. Remove Duplicates from Sorted Array
- 27. Remove Element
- 80. Remove Duplicates from Sorted Array II
- 905. Sort Array By Parity
- 75. Sort Colors (a three-pointer cousin)

## 13. Memory trick
**"Reader reads all, writer writes keepers."**

Picture two kids walking along a row of boxes. One kid opens every box. Whenever there's a toy inside, they slide it to the second kid, who puts it in the next free spot at the front. The empty boxes end up at the back on their own.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need to move all zeros to the end, keep the non-zero order, and do it in place. Can the list be empty? Can there be negative numbers?" (Negatives are fine; only 0 is special.)
2. **Brute force:** "The easy way is a second list: copy non-zeros, then pad with zeros. That's O(n) time but O(n) extra space, and the problem asks for in place."
3. **Spot the waste:** "I don't need the second list. The front of the same list can act as the 'kept' area, because I never need a slot before I've already read it."
4. **The improvement:** "I'll keep a `write` pointer for the next free slot. Scanning left to right, each non-zero gets swapped into `write`, then `write` moves. One pass, O(n) time, O(1) space, and order is kept because I place items in the order I see them."
5. **Edge cases:** "All zeros: `write` never moves, nothing changes. No zeros: `i == write` every time, so I skip the swap. One element: works either way."
6. **What interviewers look for:** that you notice "in place" and don't use extra memory; that you can explain why order is preserved; and that you think about doing fewer writes (the `i != write` check is a nice detail to mention). A good follow-up answer: "If writes were expensive, this version writes the fewest times."
