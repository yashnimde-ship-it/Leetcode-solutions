# 35. Search Insert Position (Easy)

## 1. Problem in simple words
You get a list `nums` sorted from small to big, with no repeats, and a number `target`. If `target` is in the list, return its index. If not, return the index where it **would go** if you inserted it and kept the list sorted. You must do it in **O(log n)** time.

Another way to say it: return the first index whose value is **greater than or equal to** `target`.

## 2. Example
- `nums = [1, 3, 5, 6]`, `target = 5` → `2` (5 is at index 2).
- `nums = [1, 3, 5, 6]`, `target = 2` → `1` (2 would go between 1 and 3).
- `nums = [1, 3, 5, 6]`, `target = 7` → `4` (7 is bigger than everything, so it goes at the very end).

## 3. Brute force
Walk from the left and stop at the first number that is `>= target`.

Steps:
- Look at each index `i` from left to right.
- If `nums[i] >= target`, return `i`.
- If you reach the end, the target is bigger than everything: return `n`.

```cpp
for (int i = 0; i < (int)nums.size(); i++)
    if (nums[i] >= target) return i;
return (int)nums.size();
```
- `for (int i = 0; i < (int)nums.size(); i++)`: visit every index; `(int)` converts the unsigned size to a normal integer.
- `if (nums[i] >= target) return i;`: the first number that is at least `target` is exactly where `target` is, or where it should be inserted.
- `return (int)nums.size();`: nothing was big enough, so `target` goes after the last element.

**Why it's slow:** it can check all `n` numbers, O(n). The problem demands O(log n), and it ignores that the list is sorted.

Analogy: finding where your name goes in a class register sorted A to Z by reading every name from the top.

## 4. Optimized logic
**Binary search for the first position where `nums[i] >= target` (this is called "lower bound").**

Steps:
- Keep a window `[lo, hi]` where the answer must be. Start with `lo = 0`, `hi = n`. Note: `hi = n`, not `n - 1`, because "insert at the very end" (index `n`) is a valid answer.
- While `lo < hi` (the window has more than one choice):
  - `mid` is the middle.
  - If `nums[mid] < target`, then `mid` and everything left of it are too small. The answer is to the right: `lo = mid + 1`.
  - Otherwise `nums[mid] >= target`, so `mid` **could be** the answer, and anything to its right is not the *first* one. Keep `mid` in the window: `hi = mid`.
- When `lo == hi`, the window has one choice left. That is the answer. Return `lo`.

Why this helps:
- **Runtime:** the window halves every step, so about log₂(10⁴) ≈ 14 steps at most. O(log n).
- **Memory:** three integers, no recursion: O(1) extra space.
- **One comparison per step:** unlike Day 3's Binary Search, we don't stop early on "equal". We treat "equal" like "too big" and keep shrinking. That makes the loop shorter and always gives the *first* valid slot, which also covers the "not found" case with no extra code.

Analogy: putting a new book on a shelf sorted by height. You look at the middle book. If it's shorter than yours, your spot is on the right half. If it's taller or the same, your spot is that one or somewhere to the left. Keep halving until only one gap is left.

## 5. Key concepts
- **Lower bound:** the first index where the value is `>= target`. It answers both "where is it?" and "where would it go?". Analogy: in a queue sorted by height, the first person who is at least as tall as you is where you'd stand.
- **Half-open window `[lo, hi)` style with `hi = n`:** letting `hi` start at `n` includes the "after the end" slot as a possible answer. Analogy: a parking row with 4 spots also has a "spot 5" at the end for a new car.
- **`lo < hi` with `hi = mid`:** because we keep `mid` (it might be the answer), we must loop while `lo < hi`, not `<=`. With `<=` and `hi = mid`, the loop would never end once `lo == hi`.
- **`lo = mid + 1`:** `mid` was too small, so it can't be the answer; skip it.
- **Overflow-safe middle:** `lo + (hi - lo) / 2` never exceeds `hi`, so it stays inside the `int` range.
- **Pass by reference (`vector<int>&`):** reads LeetCode's list directly, no copy.

## 6. Code
```cpp
class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size();     // answer is somewhere in [lo, hi]
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;      // middle, overflow-safe
            if (nums[mid] < target) lo = mid + 1; // mid is too small: answer is to the right
            else hi = mid;                     // mid could be the answer: keep it
        }
        return lo;                             // first index with nums[i] >= target
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable by LeetCode.
- `int searchInsert(vector<int>& nums, int target) {`: takes the sorted list (by reference, `&`, so no copy) and the target, and returns an index.
- `int lo = 0, hi = (int)nums.size();`: the answer is between index 0 and index `n` (inclusive). `(int)` turns the unsigned size into a normal `int`.
- `while (lo < hi) {`: while there's more than one possible answer, keep narrowing.
- `int mid = lo + (hi - lo) / 2;`: the middle of the window. Integer division rounds down, so `mid` is always less than `hi`, which guarantees the window shrinks.
- `if (nums[mid] < target) lo = mid + 1;`: the middle value is too small, so the answer must be after `mid`.
- `else hi = mid;`: the middle value is `>= target`, so `mid` might be the answer. Shrink from the right but keep `mid`.
- `}`: end of the loop.
- `return lo;`: now `lo == hi`, the one remaining spot, which is the first index with `nums[i] >= target` (or `n`).
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run
`nums = [1, 3, 5, 6]`, `target = 2`
| Step | lo | hi | mid | nums[mid] | Decision |
|---|---|---|---|---|---|
| 1 | 0 | 4 | 2 | 5 | 5 ≥ 2, `hi = 2` |
| 2 | 0 | 2 | 1 | 3 | 3 ≥ 2, `hi = 1` |
| 3 | 0 | 1 | 0 | 1 | 1 < 2, `lo = 1` |
| end | 1 | 1 | | | return 1 |

`target = 7`
| Step | lo | hi | mid | nums[mid] | Decision |
|---|---|---|---|---|---|
| 1 | 0 | 4 | 2 | 5 | 5 < 7, `lo = 3` |
| 2 | 3 | 4 | 3 | 6 | 6 < 7, `lo = 4` |
| end | 4 | 4 | | | return 4 |

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force | O(n) | O(1) | may check every number |
| Binary search | O(log n) | O(1) | window halves each step |

No trade-off: binary search wins on both. (`std::lower_bound(nums.begin(), nums.end(), target) - nums.begin()` does the same thing in one line, and is worth mentioning in an interview.)

## 10. Tricky parts
- **`hi = n`, not `n - 1`:** otherwise "insert at the end" can never be returned.
- **`hi = mid`, not `mid - 1`:** `mid` might be the answer, so it must stay in the window.
- **`while (lo < hi)`:** pairs with `hi = mid`. Using `<=` here makes an infinite loop.

## 11. Common mistakes
- Copying Day 3's `704` template (`hi = n - 1`, `lo <= hi`, `hi = mid - 1`) and then returning the wrong value when the target is missing. That template can work if you return `lo` at the end, but mixing the two templates is the usual bug.
- Returning `-1` when not found. This problem wants the insert position.
- Writing `(lo + hi) / 2`: fine here, but a bad habit for huge ranges.

## 12. Pattern
**Binary search on the answer boundary ("lower bound" / "first true").** Find the first position where a yes/no condition (`nums[i] >= target`) turns true.

Other problems that use it:
- 704. Binary Search (Day 3)
- 278. First Bad Version
- 34. Find First and Last Position of Element in Sorted Array
- 744. Find Smallest Letter Greater Than Target
- 875. Koko Eating Bananas (binary search on the answer itself)

## 13. Memory trick
**"Too small? Jump right. Big enough? Keep it and look left."**

Picture a shelf of books sorted by height with a gap you're looking for. If the middle book is shorter than yours, you jump past it. If it's tall enough, you put your finger on it (keep it) and look left for an even earlier spot. When your two fingers touch, that's your gap.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Sorted, distinct numbers. Return the index of target, or where it would go. O(log n) required."
2. **Brute force:** "Scan left to right and return the first index with value ≥ target, else n. O(n), too slow for the requirement."
3. **Spot the waste:** "The list is sorted, so the condition `nums[i] >= target` is false, false, ..., then true, true. I just need the first true, which binary search finds."
4. **The improvement:** "Lower bound with `lo = 0`, `hi = n`. If `nums[mid] < target`, go right with `lo = mid + 1`; else `hi = mid`. Return `lo`. O(log n) time, O(1) space."
5. **Edge cases:** "Target smaller than everything returns 0. Bigger than everything returns n. Exact match returns its index. One element works too."
6. **What interviewers look for:** a binary search that terminates and handles boundaries without guesswork. Explain *why* you use `hi = mid` with `lo < hi`, and mention `std::lower_bound` as the library version. Being able to say "this is the first-true template" shows you can reuse it on harder problems.
