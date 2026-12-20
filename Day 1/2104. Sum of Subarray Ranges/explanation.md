# 2104. Sum of Subarray Ranges (Medium) · Daily Question, 20 Dec 2026

## 1. Problem in simple words
You get a list of numbers `nums`. Look at **every** subarray (every continuous piece of the list, of any length). For each piece, its **range** is its biggest number minus its smallest number. Add up the ranges of all pieces and return the total.

## 2. Example
`nums = [1, 2, 3]` → `4`

| Subarray | Biggest | Smallest | Range |
|----------|---------|----------|-------|
| [1] | 1 | 1 | 0 |
| [2] | 2 | 2 | 0 |
| [3] | 3 | 3 | 0 |
| [1, 2] | 2 | 1 | 1 |
| [2, 3] | 3 | 2 | 1 |
| [1, 2, 3] | 3 | 1 | 2 |

Total = 0 + 0 + 0 + 1 + 1 + 2 = **4**.

Other examples: `[1, 3, 3]` → `4`, and `[4, -2, -3, 4, 1]` → `59`.

## 3. Brute force
Idea: fix a starting point, then grow the subarray one step at a time to the right, keeping track of the running biggest and smallest values.

Steps:
- For every start position `i`:
  - Set `mx` and `mn` to `nums[i]`.
  - For every end position `j` from `i` onwards, update `mx` and `mn` with `nums[j]` and add `mx - mn` to the total.

```cpp
long long total = 0;
for (int i = 0; i < n; i++) {
    int mx = nums[i], mn = nums[i];
    for (int j = i; j < n; j++) {
        mx = max(mx, nums[j]);
        mn = min(mn, nums[j]);
        total += (long long)mx - mn;
    }
}
return total;
```
- `long long total = 0;`: the answer can be huge (around 10^15), so we use a 64-bit integer.
- `for (int i = 0; i < n; i++) {`: picks where the subarray starts.
- `int mx = nums[i], mn = nums[i];`: a subarray of one element has that element as both its biggest and smallest.
- `for (int j = i; j < n; j++) {`: stretches the subarray one element at a time, ending at `j`.
- `mx = max(mx, nums[j]); mn = min(mn, nums[j]);`: the new element might be a new biggest or smallest.
- `total += (long long)mx - mn;`: adds this subarray's range. The cast prevents overflow, because `mx - mn` can be up to 2 × 10^9, which is too big for `int`.
- `return total;`: the sum of all ranges.

This is O(n²). With n ≤ 1000 it actually passes on LeetCode (about 5 lakh subarrays), but the follow-up asks for O(n).

**Why it's slow:** it visits every one of the `n × (n + 1) / 2` subarrays. Double the list and the work goes up four times.

Analogy: to find out how often each student was the tallest in some group photo, you'd re-measure everyone in every possible photo. That's a lot of measuring.

## 4. Optimized logic
Flip the question. Instead of asking "what is the range of each subarray?", ask **"how many subarrays is this number the biggest of, and how many is it the smallest of?"**

Because range = max − min, the total is:

**sum of (max of every subarray) − sum of (min of every subarray)**

and each of those sums can be built number by number:

- If `nums[j]` is the biggest in exactly `c` subarrays, it adds `nums[j] × c` to the "sum of maxes".
- To count `c`: let `left` be the nearest index to the left with a value **≥** `nums[j]`, and `right` be the nearest index to the right with a value **>** `nums[j]`. Then `nums[j]` is the biggest of every subarray that starts after `left` and ends before `right`. That's `(j − left) × (right − j)` subarrays.
- Same idea for minimums, with the comparisons flipped.

A **monotonic stack** finds `left` and `right` for every element in one pass. For the max stack, we keep indexes whose values are decreasing from bottom to top. When a bigger number `nums[i]` arrives, every smaller number on top gets popped. For a popped index `j`: `i` is its `right` (first bigger to the right), and the index now on top of the stack is its `left`. We add its contribution right there, at the moment we pop it.

At the end (`i == n`), we pretend a "wall" arrives, which pops everything left on both stacks so their contributions get counted too.

Analogy: a queue of people at a bus stop, each of a different height. For every person, ask: how far can I see to my left and to my right before someone taller blocks the view? The stretch they can see is exactly the set of groups in which they're the tallest.

## 5. Key concepts
- **Contribution technique:** instead of computing an answer for each subarray, compute how much each element contributes to the total and add those up. It helps because there are O(n²) subarrays but only n elements. Everyday analogy: to find a class's total marks, add up each student's marks once, instead of adding up the totals of every possible group of students.
- **Range = max − min, split into two sums:** total of all ranges = (sum of all subarray maxes) − (sum of all subarray mins). It helps because each half is a classic, solvable problem.
- **Counting subarrays where an element is the max:** if the nearest "blocker" on the left is at `left` and on the right is at `right`, the element is the max of `(j − left) × (right − j)` subarrays: there are `j − left` choices for the start and `right − j` choices for the end.
- **Monotonic stack:** a stack that keeps its values in sorted order (decreasing for the max stack, increasing for the min stack). When a new value breaks the order, we pop until it fits. Each index is pushed once and popped once, so the whole pass is O(n). Analogy: a row of books where you only keep the ones taller than the next book; a tall new book knocks the shorter ones off the end.
- **Handling equal values (ties):** with duplicates like `[3, 3]`, we must count each subarray's max exactly once. We pop on strictly smaller (`<`), so the left blocker is "≥" and the right blocker is ">". One side strict, one side not, means each subarray is credited to exactly one of the equal numbers.
- **Sentinel at the end:** running the loop to `i == n` and treating it as a wall flushes both stacks, so no element is forgotten.
- **`long long`:** the answer can reach about 5 × 10^5 subarrays × 2 × 10^9 = 10^15, far beyond `int`. Each contribution `nums[j] × count` can be 10^9 × 10^6, so we cast to `long long` before multiplying.
- **Runtime and memory:** the stacks are plain `vector<int>` with `reserve(n)`, so they're one compact block each and never resize. No extra arrays for left and right boundaries are needed, because contributions are added at pop time.

## 6. Code
```cpp
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        vector<int> maxSt, minSt;               // stacks of indexes
        maxSt.reserve(n);
        minSt.reserve(n);
        long long total = 0;
        for (int i = 0; i <= n; i++) {          // i == n flushes both stacks
            // Max stack: pop everything smaller than nums[i]
            while (!maxSt.empty() && (i == n || nums[maxSt.back()] < nums[i])) {
                int j = maxSt.back();
                maxSt.pop_back();
                int left = maxSt.empty() ? -1 : maxSt.back();
                total += (long long)nums[j] * (j - left) * (i - j);   // j is max here
            }
            // Min stack: pop everything bigger than nums[i]
            while (!minSt.empty() && (i == n || nums[minSt.back()] > nums[i])) {
                int j = minSt.back();
                minSt.pop_back();
                int left = minSt.empty() ? -1 : minSt.back();
                total -= (long long)nums[j] * (j - left) * (i - j);   // j is min here
            }
            maxSt.push_back(i);
            minSt.push_back(i);
        }
        return total;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer in a class called `Solution`.
- `public:`: makes the function usable from outside the class, so LeetCode can call it.
- `long long subArrayRanges(vector<int>& nums) {`: takes the list by reference (no copy) and returns a 64-bit total.
- `int n = nums.size();`: stores the length once.
- `vector<int> maxSt, minSt;`: two stacks of indexes. `maxSt` keeps values decreasing from bottom to top; `minSt` keeps them increasing.
- `maxSt.reserve(n);`: books room for up to `n` indexes, so the stack never resizes.
- `minSt.reserve(n);`: same for the min stack.
- `long long total = 0;`: running answer.
- `for (int i = 0; i <= n; i++) {`: goes through every index, plus one extra step at `i == n` that acts as a wall to empty both stacks.
- `// Max stack: pop everything smaller than nums[i]`: a comment for the next block.
- `while (!maxSt.empty() && (i == n || nums[maxSt.back()] < nums[i])) {`: keep popping while the stack has something and either we've hit the wall, or the top value is strictly smaller than the new value.
- `int j = maxSt.back();`: the index being popped. `nums[j]` is now settled as a max.
- `maxSt.pop_back();`: removes it from the stack.
- `int left = maxSt.empty() ? -1 : maxSt.back();`: the nearest index to the left with a value ≥ `nums[j]`. If there's none, use `-1` (the left edge).
- `total += (long long)nums[j] * (j - left) * (i - j);`: `nums[j]` is the max of `(j − left) × (i − j)` subarrays (here `i` is the right blocker), so add its contribution. The cast makes the multiplication happen in 64 bits.
- `}`: closes the max loop.
- `// Min stack: pop everything bigger than nums[i]`: a comment for the next block.
- `while (!minSt.empty() && (i == n || nums[minSt.back()] > nums[i])) {`: the mirror image: pop while the top value is strictly bigger than the new value (or at the wall).
- `int j = minSt.back();`: the index being popped. `nums[j]` is settled as a min.
- `minSt.pop_back();`: removes it.
- `int left = minSt.empty() ? -1 : minSt.back();`: nearest index to the left with a value ≤ `nums[j]`, or `-1`.
- `total -= (long long)nums[j] * (j - left) * (i - j);`: `nums[j]` is the min of that many subarrays, so subtract its contribution.
- `}`: closes the min loop.
- `maxSt.push_back(i);`: now that smaller values are gone, `i` joins the max stack.
- `minSt.push_back(i);`: and the min stack. (At `i == n` this pushes the wall index into empty stacks, which is harmless because the loop ends.)
- `}`: closes the `for` loop.
- `return total;`: sum of maxes minus sum of mins, which is the sum of all ranges.
- `}`: closes the function.
- `};`: closes the class.

## 8. Dry run (`nums = [1, 2, 3]`)
Stacks show indexes, with values in brackets.

| i | Pops from maxSt (j, left, contribution) | Pops from minSt (j, left, contribution) | total | maxSt after | minSt after |
|---|------------------------------------------|------------------------------------------|-------|-------------|-------------|
| 0 | none | none | 0 | [0(1)] | [0(1)] |
| 1 | j=0, left=−1: +1×1×1 = +1 | none (1 > 2 is false) | 1 | [1(2)] | [0(1), 1(2)] |
| 2 | j=1, left=−1: +2×2×1 = +4 | none | 5 | [2(3)] | [0(1), 1(2), 2(3)] |
| 3 (wall) | j=2, left=−1: +3×3×1 = +9 | j=2, left=1: −3×1×1 = −3; j=1, left=0: −2×1×2 = −4; j=0, left=−1: −1×1×3 = −3 | 4 | — | — |

Sum of maxes = 1 + 4 + 9 = 14, sum of mins = 3 + 4 + 3 = 10, answer = 14 − 10 = **4**. ✓

## 9. Time and space complexity
| Approach | Time | Extra space |
|----------|------|-------------|
| Brute force (grow each subarray) | O(n²) | O(1) |
| Monotonic stacks, contribution at pop time (our code) | O(n) | O(n) for the two stacks |

Each index is pushed and popped at most once per stack, so the total work is linear.

## 10. Tricky parts
- **Ties.** Popping on strictly smaller (`<`) makes the right blocker "first bigger" and the left blocker "previous bigger or equal". That one-strict, one-not split means each subarray's max is counted exactly once, even with equal values like `[1, 3, 3]`. Popping on `<=` instead would also work, because it just flips which side is strict. The bug to avoid is computing left and right in two separate passes with the same rule on both sides, which double counts equal values.
- **Overflow.** `nums[j] * (j - left) * (i - j)` must be computed in `long long`. Without the cast, `int` overflows long before the total is added.
- **The wall at `i == n`.** Without it, elements still sitting on the stacks at the end (like the final 3 above) would never be counted.
- **Negative numbers** work fine: a negative max or min just adds or subtracts a negative contribution.

## 11. Common mistakes
- Returning `int` instead of `long long`.
- Forgetting the `(long long)` cast before multiplying, so the product overflows in `int`.
- Computing left and right boundaries separately with the same comparison on both sides (both strict or both non-strict), which miscounts subarrays with equal values.
- Looping only to `i < n` and forgetting to empty the stacks at the end.
- Storing values instead of indexes in the stack. You need indexes to compute `j − left` and `i − j`.

## 12. Pattern
**Contribution counting with monotonic stacks.** Whenever a problem asks for a sum of mins or maxes over all subarrays, ask: "For each element, in how many subarrays is it the min (or max)?" Then use a monotonic stack to find the nearest smaller or bigger element on each side.

Related problems: 907. Sum of Subarray Minimums (exactly one half of this problem), 84. Largest Rectangle in Histogram, 496. Next Greater Element I, 739. Daily Temperatures, 2281. Sum of Total Strength of Wizards.

## 13. Memory trick
**"Don't measure every group photo; ask how far each person can see."**

Picture students standing in a line for photos. For each student, ask: how far can they see to the left and to the right before someone taller blocks their view? Every photo that fits inside that view has them as the tallest. Multiply the two distances and you know how many photos they "win". Do the same for the shortest person in each photo, then subtract: tallest-total minus shortest-total is the answer. The monotonic stack is just the queue where taller people knock shorter ones out of view.

## 14. Interview takeaway
How to talk through it out loud:
- **Restate and confirm:** "I need the sum over all subarrays of (max − min). n is up to 1000 and values can be ±10^9, so I'll use 64-bit integers."
- **Give the brute force:** "Fix a start, extend to the right, track running max and min. That's O(n²), which passes here, but the follow-up wants O(n)."
- **Spot the waste:** "There are O(n²) subarrays, but only n elements. Each subarray's max and min is one of those n elements, so I can count contributions per element instead."
- **Give the improvement:** "Split the answer into sum of maxes minus sum of mins. For each element, find how many subarrays it's the max of using the nearest greater element on each side. A monotonic stack finds those in one pass, and I add contributions when I pop. That's O(n) time and O(n) space."
- **Mention ties and overflow:** "I use a strict comparison on one side and non-strict on the other so duplicates aren't double counted, and I multiply in `long long`."
- **Edge cases:** single element (answer 0), all equal (answer 0), strictly increasing or decreasing lists, negative values, extreme values.
- **What interviewers look for:** the "contribution" reframing and a clean explanation of tie-breaking. If you can also say "this is two copies of Sum of Subarray Minimums", it shows you recognise patterns across problems.
