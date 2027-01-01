# 53. Maximum Subarray (Medium)

## 1. Problem in simple words
You get an array of integers `nums` (some can be negative). Pick a **subarray**: one unbroken block of neighbouring numbers, at least one number long. Return the **largest sum** any subarray can have.

`nums` has 1 to 100,000 numbers, each between -10,000 and 10,000. This is the famous **Kadane's algorithm**, a tiny dynamic programming idea, like 70. Climbing Stairs and 198. House Robber: each position's answer is built from the previous one.

## 2. Example
```
nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]  → 6   (the block [4, -1, 2, 1])
nums = [1]                              → 1
nums = [5, 4, -1, 7, 8]                 → 23  (the whole array)
nums = [-3, -1, -2]                     → -1  (all negative: take the single biggest number)
```

## 3. Brute force
A first idea: try every start and every end, and add up the block between them.

Steps:
- For each start `i`:
  - Keep a running `sum = 0`.
  - For each end `j` from `i` onwards, add `nums[j]` to `sum` and compare with the best.
- Return the best.

```cpp
int maxSubArray(vector<int>& nums) {
    int n = nums.size(), best = INT_MIN;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            best = max(best, sum);
        }
    }
    return best;
}
```
- `int maxSubArray(vector<int>& nums) {`: takes the array by reference (no copy).
- `int n = nums.size(), best = INT_MIN;`: `n` is the length; `best` starts at the smallest possible `int`, so any real sum beats it.
- `for (int i = 0; i < n; i++) {`: choose where the block starts.
- `int sum = 0;`: the block is empty so far.
- `for (int j = i; j < n; j++) {`: stretch the block one number at a time.
- `sum += nums[j];`: the sum of `nums[i..j]`, built by adding the new end instead of re-adding from scratch.
- `best = max(best, sum);`: keep the biggest sum seen.
- `}`: end of the inner loop.
- `}`: end of the outer loop.
- `return best;`: the answer.
- `}`: end of the function.

**Why it's slow:** there are about n²/2 blocks. With n = 100,000 that's 5 billion additions, far past LeetCode's time limit: O(n²).

Analogy: to find your best run of days in a savings diary, you check every possible "from day X to day Y" range one by one, instead of reading the diary once.

## 4. Optimized logic: Kadane's algorithm
Walk left to right. Keep `cur` = the best sum of a block that **ends exactly at the current number**. For the next number `x` there are only two choices for the best block ending at `x`:
- **extend** the best block ending at the previous number: `cur + x`, or
- **start fresh** with just `x`.

So `cur = max(cur + x, x)`. In words: if the running block's sum has become negative, it only drags `x` down, so drop it and start again at `x`. The answer is the largest `cur` seen anywhere.

Steps:
- `best = nums[0]`, `cur = 0`.
- For each `x` in `nums`: `cur = max(cur + x, x)`, then `best = max(best, cur)`.
- Return `best`.

Why this helps:
- **Runtime:** one pass, O(n): 100,000 steps instead of 5 billion.
- **Memory:** two `int`s, O(1). A textbook DP would store `dp[i]` for every `i` (an extra array of 100,000 numbers), but each step only looks at the previous value, so one variable is enough.
- **No overflow:** the biggest possible sum is 100,000 × 10,000 = 1,000,000,000, which still fits in an `int` (up to about 2.1 billion).

Analogy: you're carrying a backpack of rocks and balloons along a path. Balloons (positive numbers) lift you, rocks (negative numbers) weigh you down. If the backpack ever pulls you down overall, you tip it out and start with an empty one at the next item. You write down the best lift you ever felt.

## 5. Key concepts
- **Subarray:** a contiguous block; you can't skip elements. Why it matters: the best block ending at `x` must include the number just before `x` if it's longer than one, which is what makes the "extend or restart" rule work. Analogy: consecutive carriages of a train.
- **"Best ending here" (DP state):** `cur` answers "what's the best block that ends right at this position?". Why it helps: every block ends somewhere, so the best of these over all positions is the overall best. Analogy: each day, asking "what's my best streak that includes today?".
- **Extend or restart:** `max(cur + x, x)` is the same as "restart when `cur` is negative". Why it helps: a negative running sum can never help a future block. Analogy: not carrying yesterday's debt into a fresh start.
- **Space optimization of DP:** each step only uses the previous step, so one variable replaces a whole array. Why it helps memory: O(1) instead of O(n). Analogy: a runner only needs to know their last lap time, not a notebook of every lap, to decide how to run the next one.
- **Starting values:** `best = nums[0]` (there's always at least one number) and `cur = 0`, so the first step gives `cur = max(0 + x, x) = x`. Why it matters: it handles all-negative arrays correctly (the answer is then the largest single number, never 0).

## 6. Code
```cpp
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int best = nums[0];                     // best sum found so far (at least one number)
        int cur = 0;                            // best sum of a subarray ending at the current number
        for (int x : nums) {
            cur = max(cur + x, x);              // extend the running subarray, or start fresh at x
            best = max(best, cur);              // remember the best ending anywhere
        }
        return best;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: the function below is callable by LeetCode.
- `int maxSubArray(vector<int>& nums) {`: takes the array by reference (`&`), so it isn't copied, and returns the largest sum.
- `int best = nums[0];                     // best sum found so far (at least one number)`: the answer so far. Starting with a real element (not 0) keeps all-negative arrays correct.
- `int cur = 0;                            // best sum of a subarray ending at the current number`: before any number is read, there's no block, so 0. The first loop step turns it into `nums[0]`.
- `for (int x : nums) {`: visit every number in order; `x` is a copy of the current number (copying one `int` is free).
- `cur = max(cur + x, x);              // extend the running subarray, or start fresh at x`: the best block ending at `x`: either the old block plus `x`, or `x` alone.
- `best = max(best, cur);              // remember the best ending anywhere`: keep the biggest `cur` seen.
- `}`: end of the loop.
- `return best;`: the largest subarray sum.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]`)
| x | cur + x | x | cur (max) | best |
|---|---|---|---|---|
| start | | | 0 | -2 |
| -2 | -2 | -2 | -2 | -2 |
| 1 | -1 | 1 | 1 (restart) | 1 |
| -3 | -2 | -3 | -2 | 1 |
| 4 | 2 | 4 | 4 (restart) | 4 |
| -1 | 3 | -1 | 3 | 4 |
| 2 | 5 | 2 | 5 | 5 |
| 1 | 6 | 1 | 6 | **6** |
| -5 | 1 | -5 | 1 | 6 |
| 4 | 5 | 4 | 5 | 6 |

Answer: 6, from the block that restarted at 4 and ran to the 1: `[4, -1, 2, 1]`.

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (all start/end pairs) | O(n²) | O(1) | about n²/2 blocks |
| DP with a `dp[]` array | O(n) | O(n) | stores best-ending-here for every index |
| Kadane (ours) | O(n) | O(1) | keeps only the previous value |

No trade-off: Kadane is both the fastest and the smallest. The divide-and-conquer version the problem mentions as a follow-up is O(n log n), so it's slower; it's worth knowing only as an interview talking point.

## 10. Tricky parts
- **All numbers negative:** the answer is the biggest single number (e.g. -1), not 0. Starting `best` at 0 would be wrong.
- **Update `best` after updating `cur`,** every step, not only at the end.
- **The subarray must have at least one element,** so an empty block (sum 0) isn't allowed.

## 11. Common mistakes
- `best = 0` at the start: fails on `[-3, -1, -2]`.
- Resetting `cur` to 0 **before** adding `x` when it goes negative, then forgetting to compare `best` with a lone negative `x`.
- Using `cur = max(cur, cur + x)`: that lets you skip numbers, which breaks "contiguous".
- Trying to sort the array: sorting destroys which numbers are neighbours.
- Using sliding-window two pointers as if all numbers were positive: with negatives, shrinking the window doesn't behave predictably.

## 12. Pattern
**Kadane / "best ending here" 1-D DP with O(1) state.**

Other problems that use it:
- 70. Climbing Stairs and 198. House Robber (1-D DP kept in two variables)
- 121. Best Time to Buy and Sell Stock (Kadane on day-to-day price changes)
- 152. Maximum Product Subarray (track both max and min ending here)
- 918. Maximum Sum Circular Subarray (Kadane twice)
- 1749. Maximum Absolute Sum of Any Subarray

## 13. Memory trick
**"Carry it while it helps, drop it when it hurts."**

Picture a snowball rolling down a hill with patches of snow (positive) and hot sand (negative). It grows on snow and shrinks on sand. The moment it has melted below nothing, you don't keep rolling a puddle: you make a brand-new snowball right there. You remember the biggest snowball you ever had.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need the largest sum of a contiguous, non-empty block. Numbers can be negative. If everything is negative, I return the largest single number, right?" (Yes.)
2. **Brute force first:** "Try every start and end with a running sum: O(n²) time, O(1) space. Too slow for 10⁵."
3. **Spot the waste:** "For a fixed end, I only care about the best block ending there, and that depends only on the best block ending one step earlier."
4. **The improvement:** "Kadane: `cur = max(cur + x, x)`, `best = max(best, cur)`. One pass, O(n) time, O(1) space." Name it: interviewers like hearing "Kadane's algorithm" and "this is DP with the array compressed to one variable".
5. **Edge cases:** single element, all negative, all positive (the whole array), zeros.
6. **Follow-ups:** "Return the start and end indices": remember where `cur` last restarted and where `best` was updated. "Divide and conquer": split in half, best is left, right, or crossing the middle, O(n log n). "Circular array": problem 918.
7. **What interviewers look for:** the correct starting value for all-negative input, explaining *why* a negative running sum should be dropped, and recognizing the DP state clearly.
