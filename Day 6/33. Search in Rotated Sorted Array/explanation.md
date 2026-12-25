# 33. Search in Rotated Sorted Array (Medium)

## 1. Problem in simple words
You get a list `nums` of **different** numbers that was sorted from small to big and then **rotated**: cut at some point, with the back part moved to the front. For example `[0, 1, 2, 4, 5, 6, 7]` may become `[4, 5, 6, 7, 0, 1, 2]`. Find the position of `target`, or return `-1` if it isn't there. You must do it in **O(log n)** time, so a simple scan is not allowed.

## 2. Example
- `nums = [4, 5, 6, 7, 0, 1, 2]`, `target = 0` → `4`.
- `nums = [4, 5, 6, 7, 0, 1, 2]`, `target = 3` → `-1`.
- `nums = [1]`, `target = 0` → `-1`.

## 3. Brute force
Look at every number from left to right and return the first position that holds `target`.

Steps:
- For `i` from 0 to the end, if `nums[i] == target`, return `i`.
- If the loop ends, return `-1`.

```cpp
for (int i = 0; i < (int)nums.size(); i++)
    if (nums[i] == target) return i;
return -1;
```
- `for (int i = 0; i < (int)nums.size(); i++)`: visit every position. `(int)` turns the unsigned size into a normal int to compare cleanly.
- `if (nums[i] == target) return i;`: found it, return where.
- `return -1;`: checked everything, it's not there.

**Why it's slow:** O(n). It ignores the fact that the list is *almost* sorted, and the problem demands O(log n).

Analogy: a dictionary that someone split in the middle and put the M–Z half in front of the A–L half. Reading it page by page to find a word works, but you're ignoring that each half is still in alphabetical order.

## 4. Optimized logic
This is binary search with one extra question. Pick the middle. **One of the two halves around the middle is always properly sorted**, because the "cut" can only be in one of them.

- If `nums[lo] <= nums[mid]`, the **left half** `lo..mid` is sorted (no cut inside it).
- Otherwise the **right half** `mid..hi` is sorted.

For the sorted half, we can tell for sure whether `target` is inside it, just by checking its first and last values. If it is inside, search there. If not, it must be in the other half (if anywhere).

Steps:
- `lo = 0`, `hi = n - 1`.
- While `lo <= hi`:
  - `mid` = middle of `lo..hi`.
  - If `nums[mid] == target`, return `mid`.
  - If the left half is sorted (`nums[lo] <= nums[mid]`):
    - If `nums[lo] <= target < nums[mid]`, the target is in the left half: `hi = mid - 1`.
    - Else: `lo = mid + 1`.
  - Else (the right half is sorted):
    - If `nums[mid] < target <= nums[hi]`, the target is in the right half: `lo = mid + 1`.
    - Else: `hi = mid - 1`.
- Return `-1`.

Why this helps:
- **Runtime:** each step throws away half of what's left, so O(log n). For 5,000 numbers (the limit), that's about 13 steps instead of 5,000.
- **Memory:** three integers, O(1). No copying, no extra list.
- **One pass, not two:** another correct way first finds the rotation point with one binary search, then does a normal binary search in the right part. The version here does it all in one loop, so fewer steps.

Analogy: the split dictionary again. Open it in the middle. Look at the first word of the section and the middle word: if they're in order, that section has no cut, so you can tell at a glance whether your word belongs there. If it does, tear away the other half; if not, tear away this half. Repeat.

## 5. Key concepts
- **Binary search:** keep a range `lo..hi` that might contain the answer, check the middle, and throw away the half that can't. Analogy: guessing a number from 1 to 100 with "higher / lower" hints.
- **"One half is always sorted":** a rotation cuts a sorted list in one place. Split the list at any middle point, and the cut lands in at most one half. The other half is cleanly sorted. Analogy: if you snap a ruler in one place and then cut it in two, at least one of the two pieces is unbroken.
- **Range check on a sorted half:** in a sorted piece, `target` is inside if and only if `first <= target <= last`. That's the safe test that tells us which way to go.
- **`lo + (hi - lo) / 2`:** the middle without the risk of `lo + hi` overflowing for very large values. Here sizes are small, but it's a good habit.
- **`<=` vs `<` in the checks:** we already checked `nums[mid] == target`, so we use `target < nums[mid]` and `nums[mid] < target` to leave `mid` out. We use `<=` with `nums[lo]` and `nums[hi]` because the ends are still candidates.

## 6. Code
```cpp
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;                    // middle, without overflow
            if (nums[mid] == target) return mid;
            if (nums[lo] <= nums[mid]) {                     // left half is sorted
                if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
                else lo = mid + 1;
            } else {                                         // right half is sorted
                if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
                else hi = mid - 1;
            }
        }
        return -1;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call the function.
- `int search(vector<int>& nums, int target) {`: returns the index (or `-1`). `nums` is passed by reference (`&`) so it isn't copied.
- `int lo = 0, hi = (int)nums.size() - 1;`: the search range starts as the whole list. `(int)` makes the size a normal int before subtracting 1.
- `while (lo <= hi) {`: keep searching while the range has at least one number.
- `int mid = lo + (hi - lo) / 2;                    // middle, without overflow`: the middle index of the current range.
- `if (nums[mid] == target) return mid;`: lucky hit, return it.
- `if (nums[lo] <= nums[mid]) {                     // left half is sorted`: the first value of the range is not bigger than the middle value, so there's no cut between them: `lo..mid` is sorted. (`<=` covers the case `lo == mid`.)
- `if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;`: the target fits inside the sorted left half, so drop the right side.
- `else lo = mid + 1;`: it doesn't fit the left half, so it can only be on the right.
- `} else {                                         // right half is sorted`: otherwise the cut is in the left half, so `mid..hi` is sorted.
- `if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;`: the target fits inside the sorted right half, so drop the left side.
- `else hi = mid - 1;`: otherwise it can only be on the left.
- `}`: end of the if/else.
- `}`: end of the `while` loop.
- `return -1;`: the range became empty without finding the target.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`nums = [4, 5, 6, 7, 0, 1, 2]`, `target = 0`)
| lo | hi | mid | nums[mid] | Sorted half | Target inside it? | Action |
|---|---|---|---|---|---|---|
| 0 | 6 | 3 | 7 | left (4 ≤ 7): [4, 5, 6, 7] | 4 ≤ 0? no | lo = 4 |
| 4 | 6 | 5 | 1 | left (0 ≤ 1): [0, 1] | 0 ≤ 0 < 1? yes | hi = 4 |
| 4 | 4 | 4 | 0 | | | found, return 4 |

With `target = 3`: step 1 sends `lo = 4`; step 2 (mid 5, value 1): left half [0, 1] doesn't hold 3, so `lo = 6`; step 3 (mid 6, value 2): left half [2] doesn't hold 3, so `lo = 7`. Now `lo > hi`, return `-1`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (scan) | O(n) | O(1) | looks at every number |
| Optimized (binary search) | O(log n) | O(1) | halves the range every step |

No trade-off: binary search is faster and uses the same tiny memory.

## 10. Tricky parts
- **`nums[lo] <= nums[mid]`, with `<=`:** when the range has 1 or 2 numbers, `lo` can equal `mid`. With `<`, the code would wrongly treat a one-number left half as "not sorted".
- **Only trust the sorted half:** you can't range-check the unsorted half, because its values wrap around. Always decide using the sorted half.
- **The numbers are all different:** this is what makes `nums[lo] <= nums[mid]` a safe test. With duplicates (problem 81) you sometimes can't tell which half is sorted.

## 11. Common mistakes
- Doing a normal binary search (`if target < nums[mid] go left`), which fails on rotated input.
- Mixing up `<` and `<=` in the range checks, which can drop the target when it's at `lo` or `hi`.
- Writing `while (lo < hi)` and then forgetting to check the last remaining number.
- Searching for the rotation point and then forgetting to map indexes back.

## 12. Pattern
**Modified binary search: find the sorted half, then decide.** It builds on Day 3's 704. Binary Search and Day 5's 74. Search a 2D Matrix.

Other problems that use it:
- 153. Find Minimum in Rotated Sorted Array
- 81. Search in Rotated Sorted Array II (with duplicates)
- 162. Find Peak Element
- 34. Find First and Last Position of Element in Sorted Array
- 704. Binary Search

## 13. Memory trick
**"Half is always tidy: check the tidy half."**

Picture a bookshelf where someone slid the last few books to the front. You stand in the middle. On one side, the books are always in perfect order. You glance at the first and last book on the tidy side: if your book belongs between them, you walk that way; if not, you walk the other way. Each glance halves the shelf.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "The array was sorted, then rotated, and all values are distinct. Return target's index or -1, in O(log n). Could it be not rotated at all?" (Yes, that's fine; the code still works.)
2. **Brute force:** "A linear scan is O(n), but they asked for O(log n), which means binary search."
3. **Spot the problem:** "Normal binary search breaks because the order wraps around. But if I split at mid, one half has no wrap, so it's truly sorted."
4. **The improvement:** "At each step I find the sorted half using `nums[lo] <= nums[mid]`. If target is in that half's range, I search there; otherwise I search the other half. O(log n) time, O(1) space."
5. **Edge cases:** "One element. Not rotated. Target at the first or last index. Target smaller than everything or bigger than everything. Two elements, where `lo == mid`, which is why I use `<=`."
6. **What interviewers look for:** that you explain **why** one half must be sorted; that your `<` / `<=` choices are deliberate; and that you test on a small tricky case out loud. A strong follow-up: "With duplicates, `nums[lo] == nums[mid]` doesn't tell me which half is sorted, so I'd do `lo++` in that case, and the worst case becomes O(n)."
