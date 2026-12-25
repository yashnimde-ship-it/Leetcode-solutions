# 88. Merge Sorted Array (Easy)

## 1. Problem in simple words
You get two lists that are already **sorted** from small to big: `nums1` and `nums2`. Only the first `m` numbers of `nums1` are real; after them `nums1` has `n` empty slots (filled with `0`) waiting for the numbers of `nums2`. Put all `m + n` numbers into `nums1`, still sorted. You return nothing: LeetCode looks at `nums1` after your function ends.

## 2. Example
- `nums1 = [1, 2, 3, 0, 0, 0]`, `m = 3`, `nums2 = [2, 5, 6]`, `n = 3` → `nums1` becomes `[1, 2, 2, 3, 5, 6]`.
- `nums1 = [1]`, `m = 1`, `nums2 = []`, `n = 0` → `nums1` stays `[1]`.
- `nums1 = [0]`, `m = 0`, `nums2 = [1]`, `n = 1` → `nums1` becomes `[1]`.

## 3. Brute force
Copy all of `nums2` into the empty slots at the end of `nums1`, then sort the whole of `nums1`.

Steps:
- For each `j` from 0 to `n - 1`, write `nums2[j]` into slot `m + j` of `nums1`.
- Sort `nums1`.

```cpp
for (int j = 0; j < n; j++) nums1[m + j] = nums2[j];
sort(nums1.begin(), nums1.end());
```
- `for (int j = 0; j < n; j++) nums1[m + j] = nums2[j];`: fills the empty tail of `nums1` with the numbers of `nums2`, one by one. `m + j` is the j-th empty slot.
- `sort(nums1.begin(), nums1.end());`: sorts every slot of `nums1` from small to big. `begin()` and `end()` mark the start and the end of the list.

**Why it's slow:** sorting `m + n` numbers costs O((m + n) log(m + n)). But both lists were **already sorted**, and the sort throws that away and does the work again from zero.

Analogy: two classes have already lined up by height. To make one line, you tell everybody to scatter in the playground and line up again from scratch. It works, but both lines were already in order.

## 4. Optimized logic
Merge the two sorted lists like a zip, but **from the back**. The biggest number of all must go into the very last slot. The biggest number is either the last real number of `nums1` or the last number of `nums2`. So compare those two, put the bigger one at the back, and move left.

Why from the back? The empty slots are at the back of `nums1`. If we filled from the front, we'd write over real `nums1` numbers we haven't looked at yet. From the back, the slot we write into is always empty or already used, never a number we still need.

Steps:
- `i` points at the last real number of `nums1` (slot `m - 1`).
- `j` points at the last number of `nums2` (slot `n - 1`).
- `k` points at the last slot of `nums1` (slot `m + n - 1`), where the next biggest number goes.
- While `nums2` still has numbers (`j >= 0`):
  - If `nums1` still has numbers (`i >= 0`) and `nums1[i]` is bigger than `nums2[j]`, put `nums1[i]` at `k` and move `i` left.
  - Otherwise put `nums2[j]` at `k` and move `j` left.
  - Move `k` left.
- When `nums2` runs out, stop. Whatever is left of `nums1` is already in the right place, because it was sorted and sits at the front.

Why this helps:
- **Runtime:** each number is looked at once, so O(m + n). No sort.
- **Memory:** no extra list, only three integers, O(1) extra space. Best possible for LeetCode's memory chart.
- **Stopping when `j < 0`** instead of when both run out saves the useless copying of `nums1` numbers onto themselves.

Analogy: two sorted stacks of exam papers by marks, and an empty shelf on the right. You always take the paper with the highest marks from the top of either stack and put it on the shelf from the right end. When the second stack is empty, the first stack is already in order where it stands.

## 5. Key concepts
- **Using "sorted" as a clue:** in a sorted list, the biggest item is always at the end. So the biggest of two sorted lists is one of their two last items. You never search; you just compare two numbers. Analogy: the tallest student of two height-sorted lines is at the end of one of the lines.
- **Two pointers from the back (merge):** `i` and `j` walk backwards through the two lists while `k` walks backwards through the slots to fill. Analogy: two people hand you cards from the bottom of their sorted decks, and you place each card from right to left.
- **Filling from the back so nothing is overwritten:** `k` is always at least as far right as `i` (there are `j + 1` more numbers still to place, so `k = i + j + 1`). That's why writing at `k` never destroys an unread `nums1` number. Analogy: packing a suitcase from the far side so you never pile clothes on top of the ones you still have to fold.
- **In place:** we change `nums1` itself. That's what the problem asks, and it saves memory.
- **Post-decrement (`k--`, `i--`, `j--`):** `nums1[k--] = nums1[i--]` means "use the current `k` and `i`, then subtract 1 from both". So one line places a number and moves both pointers.
- **Pass by reference (`vector<int>&`):** the `&` means we change LeetCode's real `nums1`, not a copy. Without it, LeetCode would see no change.

## 6. Code
```cpp
class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        int i = m - 1, j = n - 1, k = m + n - 1;   // last real item of each list, last free slot
        while (j >= 0) {                           // stop once every nums2 item is placed
            if (i >= 0 && nums1[i] > nums2[j])     // the bigger one goes to the back
                nums1[k--] = nums1[i--];
            else
                nums1[k--] = nums2[j--];
        }
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects. LeetCode makes an object of it and calls our function.
- `public:`: makes the function below callable from outside the class, so LeetCode's tester can use it.
- `void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {`: our function. `void` means it returns nothing; the answer is the changed `nums1`. The `&` gives us LeetCode's real lists, not copies. `m` and `n` are how many real numbers each list has.
- `int i = m - 1, j = n - 1, k = m + n - 1;   // last real item of each list, last free slot`: three positions. `i` is the last real number of `nums1`, `j` the last of `nums2`, `k` the last slot of `nums1`. If a list is empty, its pointer starts at `-1`, which means "nothing left".
- `while (j >= 0) {                           // stop once every nums2 item is placed`: keep going while `nums2` still has a number to place. Once all of `nums2` is in, the rest of `nums1` is already correct.
- `if (i >= 0 && nums1[i] > nums2[j])     // the bigger one goes to the back`: checks that `nums1` still has numbers (`i >= 0`) **and** that its current number is bigger. The `&&` stops early if `i` is `-1`, so we never read `nums1[-1]`.
- `nums1[k--] = nums1[i--];`: put the `nums1` number into slot `k`, then move both `k` and `i` one step left.
- `else`: otherwise, the `nums2` number is bigger or equal (or `nums1` is used up).
- `nums1[k--] = nums2[j--];`: put the `nums2` number into slot `k`, then move `k` and `j` one step left.
- `}`: end of the `while` loop.
- `}`: end of the function.
- `};`: end of the class. A C++ class always ends with `};`.

## 8. Dry run (`nums1 = [1, 2, 3, 0, 0, 0]`, `m = 3`, `nums2 = [2, 5, 6]`, `n = 3`)
Start: `i = 2`, `j = 2`, `k = 5`.

| Step | nums1[i] | nums2[j] | Bigger | Write | i, j, k after | nums1 |
|---|---|---|---|---|---|---|
| 1 | 3 | 6 | 6 (nums2) | nums1[5] = 6 | 2, 1, 4 | [1, 2, 3, 0, 0, 6] |
| 2 | 3 | 5 | 5 (nums2) | nums1[4] = 5 | 2, 0, 3 | [1, 2, 3, 0, 5, 6] |
| 3 | 3 | 2 | 3 (nums1) | nums1[3] = 3 | 1, 0, 2 | [1, 2, 3, 3, 5, 6] |
| 4 | 2 | 2 | equal, take nums2 | nums1[2] = 2 | 1, -1, 1 | [1, 2, 2, 3, 5, 6] |

`j = -1`, so the loop stops. `nums1 = [1, 2, 2, 3, 5, 6]`. The first `1, 2` never moved: they were already in place.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (copy + sort) | O((m + n) log(m + n)) | O(log(m + n)) | `sort` re-sorts everything; it uses a little stack space |
| Optimized (merge from back) | O(m + n) | O(1) | each number placed once, three integers |

No trade-off: merging from the back wins on both runtime and memory.

## 10. Tricky parts
- **Go from the back, not the front:** from the front you'd overwrite `nums1` numbers before reading them.
- **The loop runs on `j >= 0` only:** leftover `nums1` numbers are already in place, so no extra loop is needed. But leftover `nums2` numbers must be copied, which the `else` branch handles when `i` becomes `-1`.
- **`m = 0`:** `i` starts at `-1`, so every step takes from `nums2`. That's correct.
- **`n = 0`:** `j` starts at `-1`, the loop never runs, `nums1` is untouched. Correct.

## 11. Common mistakes
- Merging from the front into `nums1` and losing numbers.
- Making a new list and forgetting to copy it back into `nums1` (LeetCode checks `nums1`).
- Writing `if (nums1[i] > nums2[j])` without `i >= 0 &&`, which reads `nums1[-1]` and crashes or gives garbage.
- Looping `while (i >= 0 && j >= 0)` and then forgetting the second loop that copies leftover `nums2` numbers.

## 12. Pattern
**Merge two sorted lists with two pointers.** Same idea as Day 3's 21. Merge Two Sorted Lists, but on arrays and backwards so it works in place.

Other problems that use it:
- 21. Merge Two Sorted Lists
- 977. Squares of a Sorted Array (fill the answer from the back with the biggest square)
- 349. Intersection of Two Arrays (two pointers after sorting)
- 23. Merge k Sorted Lists (the bigger version)
- 148. Sort List (merge sort uses this as its "merge" step)

## 13. Memory trick
**"Biggest goes to the back of the bus."**

Picture a bus with empty seats at the back. Two sorted queues of passengers stand outside. The conductor always calls the tallest of the two queue-ends and seats them in the last empty seat, then the next tallest in the seat before. Nobody ever has to stand up from a seat, because the back seats were empty.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Both lists are sorted. `nums1` has `m` real numbers and `n` empty slots at the end. I must merge in place into `nums1`. Can `m` or `n` be 0?" (Yes, either can.)
2. **Brute force:** "I can copy `nums2` into the empty slots and sort: O((m + n) log(m + n)) time."
3. **Spot the waste:** "Both inputs are already sorted, so sorting again wastes that. A normal merge gives O(m + n), but merging from the front would overwrite `nums1`."
4. **The improvement:** "So I merge from the back. The biggest number goes to the last slot. Three pointers, `i`, `j`, `k`, all moving left. That's O(m + n) time and O(1) space."
5. **Edge cases:** "`n = 0`: nothing to do. `m = 0`: everything comes from `nums2`. Equal numbers: either order is fine. Leftover `nums1` numbers: already in place."
6. **What interviewers look for:** that you notice the empty space is at the **end** and use it; that you can explain why writing at `k` never destroys an unread number (`k = i + j + 1`, so `k > i` while `j >= 0`); and that you don't forget the leftover `nums2` numbers. A strong follow-up: "This is the merge step of merge sort, done in place because the free space is already there."
