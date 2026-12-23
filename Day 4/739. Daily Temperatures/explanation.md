# 739. Daily Temperatures (Medium)

## 1. Problem in simple words
You get a list `temperatures`, one number per day. For each day, answer: **how many days do I have to wait until a warmer day?** If no warmer day ever comes, the answer for that day is `0`. Return all the answers as a list.

## 2. Example
`temperatures = [73, 74, 75, 71, 69, 72, 76, 73]` → `[1, 1, 4, 2, 1, 1, 0, 0]`
- Day 0 (73): day 1 (74) is warmer, wait 1.
- Day 2 (75): the next warmer day is day 6 (76), wait 4.
- Day 6 (76): nothing warmer after it, 0.

## 3. Brute force
For every day, look forward one day at a time until you find a warmer one.

Steps:
- For each day `i`:
  - Look at `j = i + 1, i + 2, ...`.
  - The first `j` with a higher temperature gives `ans[i] = j - i`.
  - If none, `ans[i]` stays 0.

```cpp
int n = temperatures.size();
vector<int> ans(n, 0);
for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
        if (temperatures[j] > temperatures[i]) { ans[i] = j - i; break; }
return ans;
```
- `vector<int> ans(n, 0);`: one answer per day, all starting at 0 ("never").
- `for (int i = 0; i < n; i++)`: pick a day.
- `for (int j = i + 1; j < n; j++)`: check every later day in order.
- `if (temperatures[j] > temperatures[i]) { ans[i] = j - i; break; }`: the first warmer day; store how far away it is and stop looking.
- `return ans;`: all the answers.

**Why it's slow:** if temperatures keep falling (e.g. 100, 99, 98, ...), every day scans to the end. That's about n²/2 checks, and `n` can be 100,000: about 5 billion steps. Too slow.

Analogy: every morning, you phone each future day one by one asking "are you warmer than today?". On a long cold stretch, you make thousands of useless calls every single morning.

## 4. Optimized logic
**Go from right to left, and reuse answers you already computed to jump ahead.**

The key idea: suppose day `j` is not warmer than day `i`. Then any day between `j` and `j`'s own next-warmer day is *also* not warmer than `j`, so it can't be warmer than day `i` either. We can jump straight to `j + ans[j]`.

Steps:
- Make `ans` with all zeros. The last day's answer is always 0.
- For `i` from the second-to-last day down to day 0:
  - Start with `j = i + 1` (tomorrow).
  - While day `j` is not warmer than day `i`:
    - If `ans[j] == 0`, day `j` has nothing warmer after it. Day `j` is not warmer than day `i` (`temperatures[j] <= temperatures[i]`), so any day warmer than day `i` would also be warmer than day `j`. Day `j` has none, so day `i` has none either: stop.
    - Otherwise jump: `j += ans[j]`.
  - If we stopped on a real warmer day, `ans[i] = j - i`.

Why this helps:
- **Runtime:** each jump skips over a whole block of days that we already know are too cold. Every day gets "jumped over" only a small number of times overall, so the total work is O(n) amortized, like the classic stack solution.
- **Memory:** the usual solution keeps a separate stack of indexes (up to `n` extra integers on a falling input). This version uses the `ans` list itself as the jump table, so the only extra memory is a few integers. `ans` is the output, which we must return anyway. That's why it scores well on LeetCode's memory chart.
- **Right to left:** we need future answers to jump, so we fill them first.

Analogy: a line of people of different heights all facing right, and each person wants to know who's the first taller person ahead of them. Walking from the back, each person asks the person in front: "Are you taller than me?" If not, they ask, "Who's the first person taller than *you*?" and look straight there, skipping everyone in between, because those people are shorter than the person in front anyway.

## 5. Key concepts
- **Next greater element:** for each item, find the first item to its right that is bigger. This is a very common interview pattern. Analogy: in a queue, the first person ahead of you who is taller.
- **Reusing earlier answers (jump pointers):** `ans[j]` tells you exactly where `j`'s next warmer day is. Following it skips work. Analogy: instead of reading a whole book chapter to find a word, you use the index at the back, which someone already built.
- **Amortized O(n):** some days need several jumps, but the total number of jumps over the whole run stays proportional to `n`. Analogy: paying a monthly bill in a few installments; some months you pay more, but the yearly total is fixed.
- **Monotonic stack (the other standard solution):** keep a stack of days whose answer isn't known yet, with temperatures going down. When a warmer day comes, pop and answer them. Same O(n) time but O(n) extra memory for the stack. Worth knowing: it's the general tool.
- **`vector<int> ans(n, 0)`:** creates a list of `n` zeros in one go, exactly the right size, with no wasted capacity.

## 6. Code
```cpp
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = (int)temperatures.size();
        vector<int> ans(n, 0);                 // ans[i] = days to wait (0 = never)
        for (int i = n - 2; i >= 0; i--) {     // go from right to left
            int j = i + 1;                     // start with tomorrow
            while (j < n && temperatures[j] <= temperatures[i]) {
                if (ans[j] == 0) { j = n; break; } // nothing warmer after j: give up
                j += ans[j];                   // jump straight to j's next warmer day
            }
            if (j < n) ans[i] = j - i;         // found a warmer day
        }
        return ans;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call the function.
- `vector<int> dailyTemperatures(vector<int>& temperatures) {`: takes the temperatures by reference (`&`, no copy) and returns the list of waits.
- `int n = (int)temperatures.size();`: number of days, converted to a normal `int`.
- `vector<int> ans(n, 0);`: `n` answers, all 0. Exactly `n` slots, nothing extra reserved.
- `for (int i = n - 2; i >= 0; i--) {`: go backwards. We start at `n - 2` because the last day's answer is always 0 and already set.
- `int j = i + 1;`: first candidate is tomorrow.
- `while (j < n && temperatures[j] <= temperatures[i]) {`: while `j` is a real day and isn't warmer than day `i`, we need to look further.
- `if (ans[j] == 0) { j = n; break; }`: day `j` has no warmer day after it. Because `temperatures[j] <= temperatures[i]`, any day warmer than day `i` would also be warmer than day `j`, and there is none. So day `i` has none either. We set `j = n` to mean "not found" and `break` leaves the loop.
- `j += ans[j];`: jump straight to day `j`'s next warmer day, skipping the days in between, which are all no warmer than day `j`.
- `}`: end of the `while`.
- `if (j < n) ans[i] = j - i;`: if we stopped on a real day, it's the first warmer one; the wait is the distance. Otherwise `ans[i]` stays 0.
- `}`: end of the `for` loop.
- `return ans;`: return the answers. Modern C++ moves the vector out of the function instead of copying it.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`[73, 74, 75, 71, 69, 72, 76, 73]`, indexes 0 to 7)
Start: `ans = [0, 0, 0, 0, 0, 0, 0, 0]`
| i | temp | j path | Result | ans after |
|---|---|---|---|---|
| 6 | 76 | j=7 (73 ≤ 76), ans[7]=0 → give up | 0 | [0,0,0,0,0,0,0,0] |
| 5 | 72 | j=6 (76 > 72) stop | 1 | [0,0,0,0,0,1,0,0] |
| 4 | 69 | j=5 (72 > 69) stop | 1 | [0,0,0,0,1,1,0,0] |
| 3 | 71 | j=4 (69 ≤ 71) jump +1 → j=5 (72 > 71) stop | 2 | [0,0,0,2,1,1,0,0] |
| 2 | 75 | j=3 (71) jump +2 → j=5 (72) jump +1 → j=6 (76 > 75) stop | 4 | [0,0,4,2,1,1,0,0] |
| 1 | 74 | j=2 (75 > 74) stop | 1 | [0,1,4,2,1,1,0,0] |
| 0 | 73 | j=1 (74 > 73) stop | 1 | [1,1,4,2,1,1,0,0] |

Answer: `[1, 1, 4, 2, 1, 1, 0, 0]`. Day 2 needed only 3 looks, skipping day 4 completely.

## 9. Complexity
| Version | Time | Extra space (besides the answer) | Why |
|---|---|---|---|
| Brute force | O(n²) | O(1) | scans forward from every day |
| Monotonic stack | O(n) | O(n) | each index pushed and popped once |
| Jump using `ans` (this code) | O(n) amortized | O(1) | follows already-computed answers |

Trade-off: the stack version is the more general pattern; the jump version saves the stack's memory. Both are O(n) time. We chose the jump version because it's equally fast and lighter on LeetCode's memory chart.

## 10. Tricky parts
- **Why `ans[j] == 0` means give up:** day `j` is not warmer than day `i` and has no warmer day after it, so nothing after `j` can beat day `i`.
- **`<=`, not `<`:** an *equal* temperature is not warmer, so we keep looking.
- **Direction:** you must go right to left, because the jumps use answers for later days.

## 11. Common mistakes
- Using `<` in the while condition and treating equal days as warmer.
- Going left to right with the jump trick: the later answers aren't ready yet.
- Storing temperatures on the stack instead of indexes (in the stack version). You need the index to compute the distance.
- Forgetting the "never warmer" case and leaving garbage instead of 0.

## 12. Pattern
**Next greater element (monotonic stack, or jump pointers).**

Other problems that use it:
- 496. Next Greater Element I
- 503. Next Greater Element II
- 901. Online Stock Span
- 84. Largest Rectangle in Histogram
- 2104. Sum of Subarray Ranges (Day 1, uses the stack version)

## 13. Memory trick
**"Ask your neighbour who *they're* waiting for."**

Picture a row of kids waiting for an ice-cream truck that only stops at houses warmer than theirs. Each kid, instead of walking door to door, asks the kid next door: "Which house are *you* waiting for?" and walks straight there. Whole streets get skipped in one step.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "For each day, distance to the next strictly warmer day, or 0. Up to 10⁵ days, temperatures 30 to 100."
2. **Brute force:** "Scan forward from each day: O(n²). A falling sequence of 10⁵ days makes that about 5 billion checks."
3. **Spot the waste:** "When I scan from day i, I re-check days that I already know about from later days' answers. Those answers tell me exactly where to jump."
4. **The improvement:** "Standard answer: a monotonic stack of unresolved indexes; when a warmer day arrives, pop and fill answers. O(n) time, O(n) space. Even lighter: go right to left and follow `ans[j]` jumps, which needs O(1) extra space and is still O(n) amortized."
5. **Edge cases:** "One day returns [0]. Strictly increasing gives all 1s except the last. Strictly decreasing gives all 0s, and the jump version stops right away for each day. Equal temperatures are not warmer."
6. **What interviewers look for:** recognising "next greater element" and reaching for a monotonic stack, explaining why each index is pushed and popped once (that's the O(n) argument), and, as a bonus, mentioning the space-saving jump trick and its trade-off. Lead with the stack in an interview, since it's the general tool, then offer the jump version as an optimisation.
