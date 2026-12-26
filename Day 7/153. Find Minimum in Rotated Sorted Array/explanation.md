# 153. Find Minimum in Rotated Sorted Array (Medium)

## 1. Problem in simple words
Someone took a sorted list of **different** numbers and "rotated" it: they cut it at some point and moved the front part to the back. For example `[0, 1, 2, 4, 5, 6, 7]` can become `[4, 5, 6, 7, 0, 1, 2]`. It may also not be rotated at all. Find the **smallest** number, and do it in O(log n) time.

## 2. Example
- `nums = [3, 4, 5, 1, 2]` → `1`
- `nums = [4, 5, 6, 7, 0, 1, 2]` → `0`
- `nums = [11, 13, 15, 17]` → `11` (not rotated)

## 3. Brute force
Look at every number and keep the smallest.

Steps:
- Start with the first number as the smallest.
- For each other number, if it is smaller, remember it.

```cpp
int best = nums[0];
for (int x : nums)
    if (x < best) best = x;
return best;
```
- `int best = nums[0];`: our smallest-so-far starts with the first number.
- `for (int x : nums)`: look at every number.
- `if (x < best) best = x;`: found a smaller one, remember it.
- `return best;`: the smallest number of all.

**Why it's slow:** it's O(n), and it ignores the fact that the list is "almost sorted". The problem demands O(log n). With 5,000 numbers that's up to 5,000 looks instead of about 13.

Analogy: a clock face has been turned so 12 isn't at the top, and you want to find where "1 o'clock" is. Reading every number around the dial works, but you could just look at a few and know which side to check.

## 4. Optimized logic
A rotated sorted list is two sorted pieces: a **left piece** with big numbers and a **right piece** with small numbers. The minimum is the first number of the right piece. Every number of the left piece is bigger than every number of the right piece, and in particular bigger than the **last** number of the whole list.

So compare the middle number with the **last number in the range** (`nums[hi]`):
- If `nums[mid] > nums[hi]`, then `mid` is in the left (big) piece. The minimum is somewhere **after** `mid`: `lo = mid + 1`.
- Otherwise `mid` is in the right (small) piece. The minimum is at `mid` or **before** it: `hi = mid`. (Not `mid - 1`, because `mid` itself might be the minimum.)
- Stop when `lo == hi`. That position is the minimum.

Steps:
- `lo = 0`, `hi = n - 1`.
- While `lo < hi`: compute `mid`, compare with `nums[hi]`, shrink the range as above.
- Return `nums[lo]`.

Why this helps:
- **Runtime:** each round cuts the range in half, so O(log n). About 13 rounds for 5,000 numbers.
- **Memory:** three integers, O(1). No copy, no sorting.
- **Comparing with `nums[hi]` instead of `nums[lo]`** works for the not-rotated case too, so no special case and fewer branches.

Analogy: in a clock face turned at random, look at the middle number of the part you haven't ruled out and at the last one. If the middle is bigger than the last, the "fall" from 12 back to 1 must happen to the right of the middle. Otherwise it happened at the middle or to its left.

## 5. Key concepts
- **Binary search on a condition, not a value:** we're not looking for a target; we're looking for the first place where "`nums[i] <= nums[last]`" becomes true. Why it helps: any yes/no question that is "no, no, no, yes, yes" across the list can be binary searched. Analogy: finding the first page of a book where the chapter changes by flipping to the middle again and again.
- **Two sorted pieces:** a rotation splits the list into a high piece then a low piece. Knowing which piece `mid` is in tells you which half to throw away. Analogy: a queue where taller kids were sent to the front: everyone in the front group is taller than everyone behind.
- **`hi = mid` vs `hi = mid - 1`:** when `mid` could be the answer, keep it in the range. This is why the loop is `while (lo < hi)` and not `<=`, because with `hi = mid` a `<=` loop could run forever.
- **Safe middle (`lo + (hi - lo) / 2`):** same value as `(lo + hi) / 2`, but can't overflow for huge indexes. It's a good habit.
- **Distinct values matter:** because no two numbers are equal, `nums[mid] > nums[hi]` is a clear signal. With duplicates (problem 154), equal values can hide which piece you're in.

## 6. Code
```cpp
class Solution {
public:
    int findMin(vector<int>& nums) {
        int lo = 0, hi = nums.size() - 1;
        while (lo < hi) {                    // stop when one candidate is left
            int mid = lo + (hi - lo) / 2;    // middle, written so it can't overflow
            if (nums[mid] > nums[hi])
                lo = mid + 1;                // mid is in the left (higher) part: minimum is to the right
            else
                hi = mid;                    // mid is in the right (lower) part: mid could be the minimum
        }
        return nums[lo];
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable from outside the class.
- `int findMin(vector<int>& nums) {`: returns the smallest number. The `&` avoids copying the list.
- `int lo = 0, hi = nums.size() - 1;`: the range we still search, from the first to the last position. The list has at least one number, so `size() - 1` is never negative here; it's stored in an `int`.
- `while (lo < hi) {                    // stop when one candidate is left`: keep halving until only one position remains.
- `int mid = lo + (hi - lo) / 2;    // middle, written so it can't overflow`: the middle position, rounded down. Because it rounds down, `mid` is always less than `hi`, so the range always shrinks.
- `if (nums[mid] > nums[hi])`: is the middle number bigger than the last number of the range?
- `lo = mid + 1;                // mid is in the left (higher) part: minimum is to the right`: yes, so `mid` and everything before it are in the big piece; throw them away.
- `else`: no, so `mid` is in the small piece.
- `hi = mid;                    // mid is in the right (lower) part: mid could be the minimum`: keep `mid`, throw away everything after it.
- `}`: end of the loop.
- `return nums[lo];`: `lo == hi` now, and it points at the minimum.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`nums = [4, 5, 6, 7, 0, 1, 2]`)
Positions: 0→4, 1→5, 2→6, 3→7, 4→0, 5→1, 6→2.

| lo | hi | mid | nums[mid] | nums[hi] | Compare | New range |
|---|---|---|---|---|---|---|
| 0 | 6 | 3 | 7 | 2 | 7 > 2 | lo = 4 |
| 4 | 6 | 5 | 1 | 2 | 1 ≤ 2 | hi = 5 |
| 4 | 5 | 4 | 0 | 1 | 0 ≤ 1 | hi = 4 |

`lo == hi == 4`, so return `nums[4] = 0`. Three looks instead of seven.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (scan all) | O(n) | O(1) | looks at every number |
| Optimized (binary search vs `nums[hi]`) | O(log n) | O(1) | halves the range each round |

No trade-off: binary search is faster and uses the same tiny memory.

## 10. Tricky parts
- **Compare with `nums[hi]`, not `nums[lo]`.** Comparing with `nums[lo]` fails on a list that isn't rotated, like `[1, 2, 3]`, unless you add a special case.
- **`hi = mid`, not `mid - 1`.** `mid` might be the minimum.
- **`while (lo < hi)`, not `<=`.** With `hi = mid`, a `<=` loop gets stuck when `lo == hi`.
- **One-element list:** the loop doesn't run and we return that element.

## 11. Common mistakes
- Writing `hi = mid - 1` and jumping past the minimum.
- Using `while (lo <= hi)` and looping forever.
- Comparing with `nums[0]` and getting the not-rotated case wrong.
- Scanning the list in O(n): it passes on LeetCode, but the interviewer asked for O(log n).

## 12. Pattern
**Binary search on a "no → yes" condition (find the boundary).** It's the cousin of Day 6's 33. Search in Rotated Sorted Array: there we found a target; here we find the rotation point.

Other problems that use it:
- 33. Search in Rotated Sorted Array (find the pivot, then search one side)
- 154. Find Minimum in Rotated Sorted Array II (with duplicates: on a tie, do `hi--`)
- 162. Find Peak Element
- 278. First Bad Version
- 35. Search Insert Position

## 13. Memory trick
**"Middle bigger than the end? The drop is to the right."**

Picture a mountain path that climbs and then suddenly drops off a cliff into a valley before climbing again. You stand in the middle and look at the far end. If you're higher than the end, the cliff is still ahead of you. If you're lower, you've already gone past it (or you're right at the bottom).

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "The array was sorted with distinct values, then rotated some number of times, possibly zero. Return the minimum in O(log n)."
2. **Brute force:** "A linear scan for the minimum is O(n), which ignores the sorted structure."
3. **Spot the waste:** "The array is two sorted pieces, high then low. Every value in the high piece is greater than the last element, every value in the low piece is at most the last element. That's a yes/no property I can binary search."
4. **The improvement:** "Compare `nums[mid]` with `nums[hi]`. If bigger, the minimum is right of `mid`: `lo = mid + 1`. Else it's at `mid` or left: `hi = mid`. Loop while `lo < hi`. O(log n) time, O(1) space."
5. **Edge cases:** "One element, not rotated at all, rotated by one (`[2, 1]`), and the minimum at the last position."
6. **What interviewers look for:** a correct loop invariant (the minimum is always inside `[lo, hi]`), choosing `hi = mid` with `lo < hi` without off-by-one bugs, and explaining why comparing with `nums[hi]` handles the not-rotated case. Expect the follow-up: "What if there are duplicates?" Answer: "When `nums[mid] == nums[hi]` I can't tell the side, so I do `hi--`; worst case becomes O(n)."
