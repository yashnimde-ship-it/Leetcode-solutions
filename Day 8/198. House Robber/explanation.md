# 198. House Robber (Medium)

## 1. Problem in simple words
Houses stand in a row, and `nums[i]` is the money in house `i`. A robber can take money from any houses, but **never from two houses next to each other** (the alarm goes off). What is the most money he can take? There are 1 to 100 houses, each with 0 to 400.

This is the next step after Day 7's 70. Climbing Stairs: same "each answer depends on the two before it" idea, with a choice added.

## 2. Example
- `nums = [1, 2, 3, 1]` → `4` (rob house 0 and house 2: 1 + 3)
- `nums = [2, 7, 9, 3, 1]` → `12` (rob houses 0, 2 and 4: 2 + 9 + 1)

## 3. Brute force
At each house there are two choices: rob it (then you must skip the next one) or skip it. Try both choices at every house with recursion and keep the better total.

Steps:
- `best(i)` = the most money from house `i` to the end.
- If `i` is past the last house, `best(i) = 0`.
- Otherwise `best(i) = max(best(i + 1), nums[i] + best(i + 2))`.
- The answer is `best(0)`.

```cpp
int best(vector<int>& nums, int i) {
    if (i >= (int)nums.size()) return 0;
    return max(best(nums, i + 1), nums[i] + best(nums, i + 2));
}
```
- `int best(vector<int>& nums, int i) {`: the most money we can get starting at house `i`. `&` avoids copying the list on every call.
- `if (i >= (int)nums.size()) return 0;`: no houses left, no money.
- `return max(best(nums, i + 1), nums[i] + best(nums, i + 2));`: either skip house `i` (move to `i + 1`), or rob it and jump to `i + 2`. Keep whichever gives more.
- `}`: end of the function.

**Why it's slow:** every call makes two more calls, so the number of calls doubles with each house: about 2ⁿ calls. And it keeps solving the same question again: `best(3)` is computed through `best(1)` and through `best(2)`, and so on. With 100 houses that is around 10²⁰ calls, which would never finish.

Analogy: planning a route by imagining every possible combination of houses from scratch, again and again, without ever writing anything down.

## 4. Optimized logic: dynamic programming with two variables
Go from left to right. For each house, the best total up to here is the better of two choices:
- **Skip** this house: keep the best total up to the previous house (`prev1`).
- **Rob** this house: its money plus the best total up to **two** houses back (`prev2`), since the house right before must be skipped.

So `cur = max(prev1, prev2 + x)`. Then slide forward: the old `prev1` becomes `prev2`, and `cur` becomes `prev1`.

Steps:
- `prev2 = 0`, `prev1 = 0` (before any house, the total is 0).
- For each house value `x`:
  - `cur = max(prev1, prev2 + x)`.
  - `prev2 = prev1`, `prev1 = cur`.
- Return `prev1`.

Why this helps:
- **Runtime:** each house is looked at once with one `max` and one add: O(n). The 2ⁿ repeats are gone because each small answer is computed once and reused.
- **Memory:** a full `dp` array of size n would work, but each step only needs the last two answers. Keeping just two `int`s gives O(1) extra memory. That puts it at the top of LeetCode's memory chart with no runtime cost.
- **No special cases:** with `prev1 = prev2 = 0` at the start, one house or two houses work without extra `if`s.

Analogy: a shopkeeper walking down a street keeps two numbers on a small chit: "best total if I stop at the last house" and "best total if I stop at the house before that". At each new house, she decides in one glance and updates the chit. She never needs the whole street's history.

## 5. Key concepts
- **Dynamic programming (DP):** solve a big problem by building it from smaller answers, and remember each smaller answer so you never compute it twice. Why it helps: turns 2ⁿ into n. Analogy: writing each step's result in a notebook instead of redoing the sum each time.
- **State and transition:** the state is "best total up to house i". The transition is `best[i] = max(best[i - 1], best[i - 2] + nums[i])`. Why it helps: once you can write this one line, the code follows. Analogy: a recipe that says "today's dish uses yesterday's and the day before's leftovers".
- **Choice at each step (take or skip):** this is what makes it harder than Climbing Stairs. There we added the two previous answers; here we pick the bigger of two options. Analogy: at each shop on a street, you either buy or walk past.
- **Space optimization (rolling variables):** when the formula only looks back two steps, keep two variables instead of a whole array. Same trick as Day 7's Climbing Stairs.
- **Overlapping subproblems:** the brute force asks the same small question many times. That's the sign DP will help.
- **Range-based for:** `for (int x : nums)` visits each house's money in order.

## 6. Code
```cpp
class Solution {
public:
    int rob(vector<int>& nums) {
        int prev2 = 0, prev1 = 0;  // best total up to two houses back, and up to the last house
        for (int x : nums) {
            int cur = max(prev1, prev2 + x);  // skip this house, or rob it on top of prev2
            prev2 = prev1;                    // slide the window one house forward
            prev1 = cur;
        }
        return prev1;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable from outside.
- `int rob(vector<int>& nums) {`: takes the list of house values by reference (`&`, no copy) and returns the biggest total.
- `int prev2 = 0, prev1 = 0;  // best total up to two houses back, and up to the last house`: before the first house both totals are 0.
- `for (int x : nums) {`: visit each house's money `x`, left to right.
- `int cur = max(prev1, prev2 + x);  // skip this house, or rob it on top of prev2`: the best total including this house's decision. Skip it and keep `prev1`, or rob it and add `x` to `prev2`.
- `prev2 = prev1;                    // slide the window one house forward`: the "last house" total now becomes the "two houses back" total.
- `prev1 = cur;`: the new "last house" total is the one we just worked out.
- `}`: end of the loop.
- `return prev1;`: after the last house, `prev1` is the best total for the whole street.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`nums = [2, 7, 9, 3, 1]`)
| House | x | prev2 | prev1 | cur = max(prev1, prev2 + x) | after: prev2, prev1 |
|---|---|---|---|---|---|
| 0 | 2 | 0 | 0 | max(0, 0 + 2) = 2 | 0, 2 |
| 1 | 7 | 0 | 2 | max(2, 0 + 7) = 7 | 2, 7 |
| 2 | 9 | 2 | 7 | max(7, 2 + 9) = 11 | 7, 11 |
| 3 | 3 | 7 | 11 | max(11, 7 + 3) = 11 | 11, 11 |
| 4 | 1 | 11 | 11 | max(11, 11 + 1) = 12 | 11, 12 |

Answer: `12` (houses 0, 2, 4: 2 + 9 + 1).

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force recursion | O(2ⁿ) | O(n) call stack | two calls per house, same questions repeated |
| Recursion + memo array | O(n) | O(n) | each `best(i)` computed once, stored |
| DP array `dp[n]` | O(n) | O(n) | one pass, keeps every answer |
| Two variables (ours) | O(n) | O(1) | one pass, keeps only the last two answers |

No trade-off: the two-variable version is the fastest and uses the least memory.

## 10. Tricky parts
- **Robbing every other house is not always best.** In `[2, 1, 1, 2]` the best is houses 0 and 3 (total 4), which skips two houses in a row. The DP handles that; a "take all even or all odd houses" shortcut doesn't.
- **Order of the updates:** compute `cur` first, then move `prev1` into `prev2`, then `cur` into `prev1`. Swapping these lines loses a value.
- **One house:** `[5]` gives `max(0, 0 + 5) = 5`. No special case needed.
- **Houses with 0 money** are fine; `max` just skips them when it helps.

## 11. Common mistakes
- Answering `max(sum of even indexes, sum of odd indexes)`. Wrong for `[2, 1, 1, 2]`.
- Writing `prev1 = cur` before `prev2 = prev1`, which makes both equal to `cur`.
- Starting a `dp` array with `dp[1] = nums[1]` instead of `max(nums[0], nums[1])`.
- Keeping a full `dp` array: correct, but uses O(n) memory for no reason.

## 12. Pattern
**1D dynamic programming with "take or skip", using rolling variables.** The direct follow-up to Day 7's 70. Climbing Stairs.

Other problems that use it:
- 70. Climbing Stairs (no choice, just add)
- 746. Min Cost Climbing Stairs
- 213. House Robber II (houses in a circle: run this twice)
- 740. Delete and Earn (turns into House Robber)
- 337. House Robber III (same idea on a tree)

## 13. Memory trick
**"Skip it, or take it plus two back."**

Picture a thief walking down a lane of houses with two pockets: the right pocket holds the best haul up to the last house, the left pocket the best haul up to the house before that. At each door he compares "right pocket" with "left pocket + this house's money", keeps the bigger one in his right pocket, and moves the old right pocket's amount to the left.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I can't take two adjacent houses; maximize the total. Values are non-negative, at least one house?"
2. **Brute force first:** "At each house I either take it or skip it, which is a recursion with two branches: O(2ⁿ)."
3. **Spot the waste:** "The same subproblem, best from house i onward, gets solved again and again. That's overlapping subproblems, so DP."
4. **The improvement:** "Define best[i] = max(best[i-1], best[i-2] + nums[i]). One pass, O(n) time. Since I only look two steps back, I keep two variables: O(1) space."
5. **Prove the formula in one sentence:** "If I rob house i, house i-1 is off-limits, so I add to best[i-2]; if I skip it, I keep best[i-1]." Interviewers want that reasoning more than the code.
6. **Edge cases:** one house, two houses, zeros, the `[2, 1, 1, 2]` case that breaks the even/odd shortcut.
7. **What interviewers look for:** a clear state definition, the recurrence, and the space optimization. A common follow-up is House Robber II (circle): "run the same code on houses 0..n-2 and 1..n-1, take the max". Mentioning it shows you see the pattern.
