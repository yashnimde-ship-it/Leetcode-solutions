# 70. Climbing Stairs (Easy)

## 1. Problem in simple words
There is a staircase with `n` steps. Each move, you climb either **1 step** or **2 steps**. In how many different ways can you reach the top? Different order counts as different: `1 + 2` and `2 + 1` are two ways. `n` is between 1 and 45.

## 2. Example
- `n = 2` → `2` (`1+1`, `2`)
- `n = 3` → `3` (`1+1+1`, `1+2`, `2+1`)
- `n = 4` → `5` (`1+1+1+1`, `1+1+2`, `1+2+1`, `2+1+1`, `2+2`)

## 3. Brute force
Try every choice with recursion. From step `n`, your last move was either 1 step (from `n - 1`) or 2 steps (from `n - 2`). So the number of ways to reach `n` is the ways to reach `n - 1` plus the ways to reach `n - 2`.

Steps:
- If `n` is 0 or 1, there is exactly 1 way (do nothing, or take one step).
- Otherwise return `ways(n - 1) + ways(n - 2)`.

```cpp
int climbStairs(int n) {
    if (n <= 1) return 1;
    return climbStairs(n - 1) + climbStairs(n - 2);
}
```
- `int climbStairs(int n) {`: the function asks "how many ways to reach step `n`?"
- `if (n <= 1) return 1;`: the base case. Step 0 (standing at the bottom) and step 1 have exactly one way each.
- `return climbStairs(n - 1) + climbStairs(n - 2);`: the last move was a 1-step or a 2-step, so add the two cases.
- `}`: end of the function.

**Why it's slow:** the same questions get asked again and again. `ways(5)` asks `ways(4)` and `ways(3)`; `ways(4)` asks `ways(3)` again; and so on. The number of calls grows like 1.6ⁿ. For `n = 45` that is billions of calls: Time Limit Exceeded.

Analogy: a teacher asks the class "what is 37 × 12?" five times in one lesson, and each time everyone does the full multiplication again instead of writing the answer on the board once.

## 4. Optimized logic
Notice that `ways(i)` depends only on the **two values just before it**. So build the answer from the bottom up, step 2, then 3, and so on to `n`, and remember only the last two values.

Steps:
- `a = 1` (ways to reach step 0), `b = 1` (ways to reach step 1).
- For each step `i` from 2 to `n`:
  - `c = a + b` (ways to reach step `i`).
  - Slide forward: `a = b`, `b = c`.
- Return `b`.

These numbers are the **Fibonacci numbers**: 1, 1, 2, 3, 5, 8, 13, …

Why this helps:
- **Runtime:** each step is computed once, so O(n). For `n = 45` that is 44 additions, instant.
- **Memory:** only three integers, O(1). A full `dp` array of size `n + 1` would also be O(n) time but O(n) memory; we don't need the old values, so we don't keep them.
- **No recursion:** no function-call overhead and no stack growth.

Analogy: climbing a ladder while holding a counter in each hand. Your left hand holds "ways to the rung two below", your right hand "ways to the rung just below". Add them for the new rung, then shift: right moves to left, new number goes to right.

## 5. Key concepts
- **Recurrence (breaking a problem into smaller ones):** `ways(n) = ways(n - 1) + ways(n - 2)`. Why it helps: it turns "count all paths" into "add two smaller answers". Analogy: the number of ways to reach your house = ways to reach the street before it, by either of the two roads that lead in.
- **Overlapping subproblems:** the same smaller question shows up many times. That is the sign that remembering answers will save huge time. Analogy: the same relative asks you the same question at every wedding; write the answer on a card once.
- **Dynamic programming (bottom-up):** solve the small cases first and build up to the big one, storing answers instead of recomputing them. Analogy: building a wall brick by brick from the ground, instead of starting at the top and digging down every time.
- **Rolling variables (space optimization):** when each answer only needs the last few answers, keep only those few in variables. Why it helps: memory drops from O(n) to O(1). Analogy: a train ticket checker who only needs the current and previous station, not the whole route.
- **Base cases:** `ways(0) = 1` and `ways(1) = 1`. Picking them right makes the formula work from step 2 with no special code.
- **Overflow check:** for `n = 45` the answer is 1,836,311,903, which still fits in an `int` (max about 2.147 billion), so `int` is enough.

## 6. Code
```cpp
class Solution {
public:
    int climbStairs(int n) {
        int a = 1, b = 1;          // ways to reach step 0 and step 1
        for (int i = 2; i <= n; i++) {
            int c = a + b;         // ways(i) = ways(i - 2) + ways(i - 1)
            a = b;                 // slide the window one step up
            b = c;
        }
        return b;                  // ways to reach step n
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable from outside the class.
- `int climbStairs(int n) {`: takes the number of steps and returns the number of ways as an `int`.
- `int a = 1, b = 1;          // ways to reach step 0 and step 1`: `a` holds the answer for two steps back, `b` for one step back. At the start these are step 0 and step 1, both 1.
- `for (int i = 2; i <= n; i++) {`: compute steps 2, 3, …, `n` in order. If `n` is 1, the loop never runs.
- `int c = a + b;         // ways(i) = ways(i - 2) + ways(i - 1)`: the new answer is the sum of the two before it.
- `a = b;                 // slide the window one step up`: the old "one back" becomes the new "two back".
- `b = c;`: the new answer becomes the new "one back".
- `}`: end of the loop.
- `return b;                  // ways to reach step n`: after the loop, `b` holds the answer for step `n` (or step 1 if `n` is 1).
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`n = 5`)
| i | a (ways(i-2)) | b (ways(i-1)) | c = a + b | a, b after |
|---|---|---|---|---|
| start | 1 | 1 | | 1, 1 |
| 2 | 1 | 1 | 2 | 1, 2 |
| 3 | 1 | 2 | 3 | 2, 3 |
| 4 | 2 | 3 | 5 | 3, 5 |
| 5 | 3 | 5 | 8 | 5, 8 |

Return `b = 8`. There are 8 ways to climb 5 steps.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (plain recursion) | O(1.6ⁿ) | O(n) | repeats the same calls; recursion stack depth n |
| Memoized recursion / dp array | O(n) | O(n) | each step once, but stores every answer |
| Optimized (two variables) | O(n) | O(1) | each step once, keeps only the last two |

No trade-off here: the two-variable version is the fastest and smallest. (There's an O(log n) matrix-power method, but for `n ≤ 45` it's slower in practice and much harder to read.)

## 10. Tricky parts
- **`n = 1`:** the loop doesn't run, and we return `b = 1`. Correct.
- **Order of updates:** you must compute `c` before changing `a` and `b`; doing `a = b` first would lose the old `a`.
- **Order of moves counts:** `1+2` and `2+1` are different, which is exactly why it's Fibonacci and not a simple count of how many 2s you use.

## 11. Common mistakes
- Using plain recursion and getting Time Limit Exceeded around `n = 40`.
- Off-by-one base cases, like `ways(1) = 1, ways(2) = 1`, which shifts every answer.
- Updating `a` and `b` in the wrong order and losing a value.
- Building a `vector<int> dp(n + 1)` and then reading `dp[2]` when `n = 1` (out of bounds).

## 12. Pattern
**1-D dynamic programming with a Fibonacci-style recurrence and rolling variables.** Your first DP problem.

Other problems that use it:
- 509. Fibonacci Number
- 1137. N-th Tribonacci Number (three variables instead of two)
- 746. Min Cost Climbing Stairs
- 198. House Robber (`best(i) = max(best(i-1), best(i-2) + money[i])`)
- 91. Decode Ways

## 13. Memory trick
**"Every step is the sum of the two steps below."**

Picture each stair with a number painted on it. To paint a stair, you just look at the two stairs below and add their numbers: 1, 1, 2, 3, 5, 8… You never look further down than two steps, so you only carry two paint cans.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I can take 1 or 2 steps at a time; count distinct orders to reach step `n`. `n` is at most 45, so the answer fits in an int."
2. **Brute force:** "The last move was 1 or 2 steps, so `ways(n) = ways(n-1) + ways(n-2)`. Plain recursion is exponential, about 1.6ⁿ calls."
3. **Spot the waste:** "The same subproblems are solved many times. I can memoize, or better, build bottom-up."
4. **The improvement:** "Bottom-up DP is O(n) time. Since each value only needs the previous two, I keep two variables, so O(1) space."
5. **Edge cases:** "`n = 1` returns 1, `n = 2` returns 2, and `n = 45` is about 1.8 billion, which still fits in a 32-bit int."
6. **What interviewers look for:** that you find the recurrence by thinking about the **last move**, that you recognize overlapping subproblems, and that you go from recursion to memoization to rolling variables, saying the complexity at each step. A strong follow-up: "If I could take 1, 2 or 3 steps, I'd add three previous values; if steps had costs, it becomes 746. Min Cost Climbing Stairs."
