# 26. Remove Duplicates from Sorted Array (Easy)

## 1. Problem in simple words
You get a list of numbers `nums` that is already **sorted** from small to big. Some numbers repeat. Change the list **in place** so that the first `k` slots hold each different number once, in the same order, and return `k`. What sits after slot `k` doesn't matter.

## 2. Example
- `nums = [1, 1, 2]` → return `2`, and the front of the list becomes `[1, 2, _]`.
- `nums = [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]` → return `5`, front becomes `[0, 1, 2, 3, 4, _, _, _, _, _]`.

The `_` slots can hold anything; LeetCode only checks the first `k`.

## 3. Brute force
Put every number into a `set` (which keeps one copy of each value, in sorted order), then copy the set back to the front of `nums`.

Steps:
- Make a `set<int>` and insert every number. Duplicates are thrown away automatically.
- Walk through the set and write its values into `nums` from slot 0.
- Return the size of the set.

```cpp
set<int> seen(nums.begin(), nums.end());
int k = 0;
for (int x : seen) nums[k++] = x;
return k;
```
- `set<int> seen(nums.begin(), nums.end());`: builds a set from all numbers in `nums`. A set stores each value once and keeps them sorted.
- `int k = 0;`: the next slot to write into.
- `for (int x : seen) nums[k++] = x;`: for each unique value, write it into `nums[k]`, then move `k` one step right (`k++` uses the old value, then adds 1).
- `return k;`: how many unique values we wrote.

**Why it's slow:** each insert into a `set` takes O(log n) time, so building it costs O(n log n). The set also stores up to `n` numbers in separate tree nodes, which is O(n) extra memory and lots of small memory allocations. Worst of all, it ignores the best clue in the problem: the list is **already sorted**.

Analogy: your bookshelf is already in alphabetical order, and you want to remove duplicate copies. The brute force takes every book off the shelf, sorts them all again into a new pile on the floor, and then puts them back. You did a huge job the shelf had already done for you.

## 4. Optimized logic
**Because the list is sorted, equal numbers always sit next to each other.** So a number is "new" exactly when it is different from the last number we kept.

Steps:
- The first number is always kept, so `write` starts at 1 (the next free slot after it).
- Walk `i` from slot 1 to the end.
- Compare `nums[i]` with `nums[write - 1]`, the last number we kept.
- If they differ, it's a new value: copy it into `nums[write]` and move `write` one step right.
- If they are equal, it's a repeat: skip it.
- At the end, `write` is the count of unique values.

Why this helps:
- **Runtime:** one pass over the list, O(n), with only a simple comparison per number. No tree, no hashing.
- **Memory:** no extra container at all, only two integers, so O(1) extra space. That's the best possible for LeetCode's memory chart.
- **Comparing with the last kept value (`nums[write - 1]`)** instead of the previous slot (`nums[i - 1]`) also works here, but it reads the value we actually care about: "is this different from what's already on the clean shelf?" That same idea extends to problem 80 (keep at most 2 copies) by comparing with `nums[write - 2]`.
- **Writing only new values:** we never write repeats, so the number of writes is as small as possible.

Analogy: you're a ticket checker at a sorted queue where twins stand together. You keep a clean line at the front. For each person, you look only at the last person you let into the clean line. If this person looks different, they join the clean line. If they look the same, they're a twin and step aside.

## 5. Key concepts
- **Using "sorted" as a clue:** in a sorted list, all copies of a value are side by side. That means you only ever need to compare with a neighbour, never search the whole list. Analogy: in a sorted attendance register, all the "Sharma"s are together, so you spot repeats by looking one line up.
- **Two pointers, same direction (reader and writer):** `i` reads every number; `write` marks the next free slot in the clean part. `write` is never ahead of `i`, so we never overwrite a number we still need to read. Analogy: one person reads out marks from a stack of answer sheets, another writes only the new ones into a neat list.
- **In place:** we change `nums` itself instead of building a new list, saving memory. Analogy: rearranging books on the same shelf instead of moving them to the floor.
- **`nums[write++] = nums[i]`:** the "post-increment" `write++` means "use the current value of `write` as the slot, then add 1". So it writes into the free slot and moves the writer in one short line.
- **Pass by reference (`vector<int>&`):** the `&` means we work on LeetCode's real list, not a copy. That's why LeetCode can see our changes after the function returns.

## 6. Code
```cpp
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int write = 1;                                   // nums[0] is always kept
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] != nums[write - 1])              // new value: not equal to the last kept one
                nums[write++] = nums[i];                 // keep it, then move the writer
        }
        return write;                                    // number of unique values
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects. It makes an object of this class and calls our function on it.
- `public:`: makes the function below callable from outside the class, so LeetCode's tester can use it.
- `int removeDuplicates(vector<int>& nums) {`: our function. It returns an `int` (the count `k`). `vector<int>& nums` means we get LeetCode's real list by reference (`&`), so our changes stay.
- `int write = 1;                                   // nums[0] is always kept`: the next free slot in the clean part. Slot 0 already holds the first number, which is always unique, so the clean part starts with 1 item. (The problem says the list has at least 1 number, so slot 0 always exists.)
- `for (int i = 1; i < (int)nums.size(); i++) {`: `i` reads every slot from 1 to the end. `nums.size()` returns an unsigned type; `(int)` turns it into a normal int so the comparison with `i` is clean and has no warning.
- `if (nums[i] != nums[write - 1])              // new value: not equal to the last kept one`: `nums[write - 1]` is the last number in the clean part. If the current number is different, it's a new value.
- `nums[write++] = nums[i];                 // keep it, then move the writer`: copy the new value into the free slot, then move `write` one step right so the next new value goes after it.
- `}`: end of the `for` loop.
- `return write;                                    // number of unique values`: the clean part holds `write` numbers, which is exactly `k`.
- `}`: end of the function.
- `};`: end of the class. A C++ class always ends with `};`.

## 8. Dry run (`nums = [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]`)
The clean part is `nums[0 .. write-1]`.

| i | nums[i] | last kept nums[write-1] | Action | write after | clean part |
|---|---|---|---|---|---|
| start | | | | 1 | [0] |
| 1 | 0 | 0 | same, skip | 1 | [0] |
| 2 | 1 | 0 | new: nums[1] = 1 | 2 | [0, 1] |
| 3 | 1 | 1 | same, skip | 2 | [0, 1] |
| 4 | 1 | 1 | same, skip | 2 | [0, 1] |
| 5 | 2 | 1 | new: nums[2] = 2 | 3 | [0, 1, 2] |
| 6 | 2 | 2 | same, skip | 3 | [0, 1, 2] |
| 7 | 3 | 2 | new: nums[3] = 3 | 4 | [0, 1, 2, 3] |
| 8 | 3 | 3 | same, skip | 4 | [0, 1, 2, 3] |
| 9 | 4 | 3 | new: nums[4] = 4 | 5 | [0, 1, 2, 3, 4] |

Return `5`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (set) | O(n log n) | O(n) | each set insert is O(log n); the set holds up to n values |
| Optimized (two pointers) | O(n) | O(1) | one pass, two integers |

No trade-off: the two-pointer version wins on both runtime and memory.

## 10. Tricky parts
- **Start `write` at 1, not 0:** the first number is always kept. Starting at 0 would compare with `nums[-1]`, which is outside the list.
- **Compare with the last kept value, not just any earlier value:** because the list is sorted, the last kept value is the only one that could equal the current number.
- **Return the count, not the list:** LeetCode reads `k` from your return value and then checks the first `k` slots of `nums`.

## 11. Common mistakes
- Calling `nums.erase()` on every duplicate. Each erase shifts all later numbers left, so it becomes O(n²) in the worst case.
- Using a `set` or `unordered_set`: it works, but it throws away the "sorted" clue and costs extra memory.
- Returning `write - 1` or `write + 1` (off by one). `write` already equals the number of kept values.
- Forgetting the `&` in `vector<int>& nums`, so you change a copy and LeetCode sees no change.

## 12. Pattern
**Two pointers, same direction (read and write).** One pointer scans, the other marks where the next "good" item goes. Same idea as Day 4's 283. Move Zeroes.

Other problems that use it:
- 27. Remove Element
- 80. Remove Duplicates from Sorted Array II (compare with `nums[write - 2]`)
- 283. Move Zeroes
- 83. Remove Duplicates from Sorted List (the linked-list version)
- 905. Sort Array By Parity

## 13. Memory trick
**"Sorted twins stand together: keep a face only if it's new."**

Picture a school photo line sorted by height, where twins always stand side by side. You walk down the line with a camera. You only take a photo of someone if they look different from the last person you photographed. Twins get skipped, and your photo album (the front of the list) ends up with one photo per face.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "The list is sorted and I must keep one copy of each value at the front, in place, and return how many there are. Is it guaranteed non-empty? Does the order need to stay the same?" (Yes, at least one number, and since it's sorted the order stays sorted.)
2. **Brute force:** "I could put everything in a set and write it back. That's O(n log n) time and O(n) extra space."
3. **Spot the waste:** "The set does sorting and duplicate-finding work that the input already did for me. Since it's sorted, duplicates are neighbours, so one comparison tells me if a number is new."
4. **The improvement:** "I'll keep a `write` pointer for the next free slot. For each number, if it differs from `nums[write - 1]`, I copy it to `nums[write]` and move `write`. That's one pass, O(n) time, O(1) space."
5. **Edge cases:** "One element: the loop doesn't run, return 1. All the same: `write` stays 1. All different: every number is copied onto itself and `write` ends at n."
6. **What interviewers look for:** that you use the word "sorted" as a hint; that you can explain why `write` never passes `i` (so nothing is overwritten too early); and that you can extend it. A strong follow-up: "If I could keep at most two copies (problem 80), I'd compare with `nums[write - 2]` instead."
