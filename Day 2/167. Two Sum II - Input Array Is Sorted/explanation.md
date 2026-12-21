# 167. Two Sum II - Input Array Is Sorted (Medium)

## 1. Problem in simple words
You get a list `numbers` that is already sorted from small to big, and a `target`. Find the two different positions whose numbers add up to `target`. Positions are counted from **1**, not 0. There is always exactly one answer, and you must use only constant extra memory.

## 2. Example
- `numbers = [2, 7, 11, 15]`, `target = 9` → `[1, 2]`, because 2 + 7 = 9.
- `numbers = [2, 3, 4]`, `target = 6` → `[1, 3]`, because 2 + 4 = 6.
- `numbers = [-1, 0]`, `target = -1` → `[1, 2]`.

## 3. Brute force
Try every pair of positions.

Steps:
- For each `i`, for each `j` after `i`, check whether `numbers[i] + numbers[j] == target`.
- Return the first pair that works, as 1-based positions.

```cpp
for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
        if (numbers[i] + numbers[j] == target)
            return {i + 1, j + 1};
return {};
```
- `for (int i = 0; i < n; i++)`: pick the first number.
- `for (int j = i + 1; j < n; j++)`: pick a second number after it, so we never use the same position twice.
- `if (numbers[i] + numbers[j] == target)`: does this pair add up?
- `return {i + 1, j + 1};`: yes, return positions counted from 1.
- `return {};`: only reached if no pair works (can't happen here).

**Why it's slow:** up to 30,000 numbers means about 45 crore pairs. It also completely ignores the fact that the list is sorted, which is the big hint.

You might think of the hash map from 1. Two Sum. It's O(n) time, but it uses O(n) extra memory, and this problem asks for constant memory.

Analogy: you need two notes that add up to ₹900 from a wallet where notes are arranged from smallest to largest. Brute force is trying every pair of notes one by one, even though the arrangement already tells you which way to look.

## 4. Optimized logic
**Two pointers: one at the smallest number, one at the largest.** Look at their sum:
- Equal to target: done.
- Too small: the only way to get bigger is to move the left pointer right (to a bigger number).
- Too big: the only way to get smaller is to move the right pointer left (to a smaller number).

Steps:
- `left = 0`, `right = n - 1`.
- While `left < right`: compute `sum`; return if equal; else move `left++` if `sum < target`, `right--` if `sum > target`.

Why moving is safe: if `sum` is too small, then `numbers[left]` paired with *any* number at or before `right` is also too small (they're all ≤ `numbers[right]`). So `numbers[left]` can never be part of the answer and we can drop it. The same logic drops `numbers[right]` when the sum is too big. Each step throws away one number for good.

Why this helps:
- **Runtime:** O(n) — each step moves one pointer, and they meet after at most n steps.
- **Memory:** O(1) — only two integers. No hash map nodes, no extra arrays. This wins on LeetCode's memory chart.

Analogy: two people on a see-saw. If the left side is too light (sum too small), move the lighter kid's spot towards heavier kids. If it's too heavy, move the right side towards lighter kids. You never need to go back.

## 5. Key concepts
- **Sorted input as a hint:** whenever a problem says "sorted", think binary search or two pointers. Sorting tells you which direction makes a sum bigger or smaller. Analogy: in a sorted phone book you know whether to flip forward or back.
- **Two pointers from both ends:** two indexes moving towards each other, each move safely ruling out one element. Same idea as 125. Valid Palindrome, but here we move only one pointer per step, chosen by the sum.
- **Elimination argument:** each move is justified because the dropped number can't be in any valid pair. This is what makes the greedy moves correct, not just fast.
- **1-based indexing:** LeetCode wants positions starting at 1, so we return `left + 1` and `right + 1`.
- **Brace return `{a, b}`:** C++ builds the `vector<int>` directly from the braces. No temporary push_backs.
- **Why not binary search for each number:** that's O(n log n). It works, but two pointers is O(n) and simpler.

## 6. Code
```cpp
class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int left = 0, right = (int)numbers.size() - 1;  // smallest and largest
        while (left < right) {
            int sum = numbers[left] + numbers[right];
            if (sum == target) return {left + 1, right + 1};  // 1-indexed answer
            if (sum < target) left++;   // need a bigger sum: move left up
            else right--;               // need a smaller sum: move right down
        }
        return {};  // never reached: exactly one answer is guaranteed
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: so LeetCode can call the function.
- `vector<int> twoSum(vector<int>& numbers, int target) {`: returns a vector of two positions. `&` means we read LeetCode's list directly, without copying it.
- `int left = 0, right = (int)numbers.size() - 1;`: `left` at the smallest number, `right` at the largest. `(int)` converts the unsigned size to a signed int before subtracting.
- `while (left < right) {`: keep going while the pointers are at two different positions.
- `int sum = numbers[left] + numbers[right];`: add the two current numbers. Values are at most 1,000 in size, so `int` never overflows here.
- `if (sum == target) return {left + 1, right + 1};`: found it; return 1-based positions.
- `if (sum < target) left++;`: too small, so drop the smallest number and move to a bigger one.
- `else right--;`: too big, so drop the largest number and move to a smaller one.
- `}`: end of the loop.
- `return {};`: an empty vector; the compiler needs a return here even though the problem guarantees we never reach it.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`numbers = [2, 7, 11, 15]`, `target = 9`)
| Step | left (value) | right (value) | sum | Action |
|---|---|---|---|---|
| 1 | 0 (2) | 3 (15) | 17 | too big → right-- |
| 2 | 0 (2) | 2 (11) | 13 | too big → right-- |
| 3 | 0 (2) | 1 (7) | 9 | equal → return [1, 2] |

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force | O(n²) | O(1) | every pair |
| Hash map (Two Sum I idea) | O(n) | O(n) | one map entry per number |
| Binary search per number | O(n log n) | O(1) | search the partner for each element |
| Two pointers (ours) | O(n) | O(1) | each step drops one number |

Two pointers is best on both time and memory, which is why it tops both LeetCode charts.

## 10. Tricky parts
- **Answer is 1-based:** returning `{left, right}` is wrong by one.
- **Duplicates:** `[1, 1, 3]` with target 2 → `[1, 2]`. Works because `left < right` keeps them different positions.
- **Negative numbers:** the logic only relies on sorted order, so negatives are fine.

## 11. Common mistakes
- Forgetting the `+ 1` on both indexes.
- Using `left <= right`, which can pair a number with itself.
- Moving both pointers at once, which can skip the answer.
- Reaching for a hash map, which breaks the "constant extra space" rule.

## 12. Pattern
**Two pointers on a sorted array (opposite ends).** Also used in:
- 15. 3Sum
- 16. 3Sum Closest
- 11. Container With Most Water
- 977. Squares of a Sorted Array
- 1099. Two Sum Less Than K

## 13. Memory trick
**"Too small? Left walks. Too big? Right walks."**
Picture two kids at the ends of a sorted line of weights. They each hold one weight and step on a scale. If the scale shows less than the target, the left kid swaps for the next heavier weight. If it shows more, the right kid swaps for the next lighter one. They never walk backwards.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Sorted ascending, exactly one answer, can't reuse the same element, return 1-based indexes, and constant extra space."
2. **Brute force:** "Check all pairs: O(n²). A hash map gives O(n) but O(n) space, which breaks the constraint."
3. **Spot the waste:** "The array is sorted, so I know which direction increases or decreases the sum. Checking all pairs ignores that."
4. **The improvement:** "Start at both ends. If the sum is small, move left right; if big, move right left. Each move rules out one element for good, so it's O(n) time and O(1) space."
5. **Edge cases:** "Duplicates, negatives, the two-element array."
6. **What interviewers look for:** the *proof* of why moving a pointer can't skip the answer (the elimination argument), and that you noticed the space constraint. Mentioning that this becomes the inner loop of 3Sum shows you see the bigger pattern.
