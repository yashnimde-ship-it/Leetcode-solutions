# 268. Missing Number (Easy)

## 1. Problem in simple words
You get `n` different numbers, all taken from the range `0` to `n`. That range holds `n + 1` numbers, so exactly one is missing. Find it. The list has 1 to 10,000 numbers, all different.

## 2. Example
- `nums = [3, 0, 1]` → `2` (n = 3, range 0..3, and 2 is missing)
- `nums = [0, 1]` → `2` (n = 2, range 0..2, and 2 is missing)
- `nums = [9, 6, 4, 2, 3, 5, 7, 0, 1]` → `8`

## 3. Brute force
Try each number from `0` to `n`, and search the list for it. The first one you can't find is the answer.

Steps:
- For `k = 0, 1, 2, …, n`:
  - Search `nums` for `k`.
  - Not found? Return `k`.

```cpp
int n = nums.size();
for (int k = 0; k <= n; k++) {
    bool found = false;
    for (int x : nums)
        if (x == k) { found = true; break; }
    if (!found) return k;
}
return -1;
```
- `int n = nums.size();`: the list length, which is also the top of the range.
- `for (int k = 0; k <= n; k++) {`: try every number in `0..n`. Note `<=`, because `n` itself can be the missing one.
- `bool found = false;`: we haven't seen `k` yet.
- `for (int x : nums)`: look at every number in the list.
- `if (x == k) { found = true; break; }`: found it, stop searching (`break` leaves the inner loop).
- `if (!found) return k;`: not in the list, so `k` is missing.
- `}`: end of the outer loop.
- `return -1;`: never reached, the problem promises one number is missing.

**Why it's slow:** up to `n + 1` searches of `n` numbers each, so about `n²` steps: 100 million for `n = 10,000`.

Analogy: a teacher takes attendance by calling roll number 0, then looking at every face in the class, then calling roll number 1 and looking at every face again, and so on.

Other options: sort and find the first `nums[i] != i` (O(n log n)), or mark each number in a `bool` array of size `n + 1` (O(n) time, but O(n) memory).

## 4. Optimized logic: the sum trick
We already know what the total of `0 + 1 + … + n` should be. A formula gives it instantly: `n × (n + 1) / 2`. Add up what we actually have. The difference is exactly the missing number.

Steps:
- `expected = n × (n + 1) / 2`.
- `actual = sum of nums`.
- Return `expected - actual`.

Why this helps:
- **Runtime:** one pass to add the numbers, O(n), and the formula is one multiplication. Adding is the cheapest thing a CPU does, so this is very fast.
- **Memory:** two `int`s, O(1). No `bool` array, no hash set, no sorting.
- **Overflow check:** `n ≤ 10,000`, so `expected` is at most `10,000 × 10,001 / 2 = 50,005,000`. That fits easily in an `int` (up to about 2.1 billion), so we don't need `long long`.

An equally good choice is XOR (`0 ^ 1 ^ … ^ n ^ all nums`): pairs cancel and the missing number is left, just like Day 7's 136. Single Number. XOR never overflows, which matters when the range is huge. Here the sum is shorter and just as fast.

Analogy: a shopkeeper knows a full box holds sweets numbered 0 to 10 that add up to 55. She adds the numbers on the sweets still in the box and gets 48. Without searching, she knows sweet number 7 is missing.

## 5. Key concepts
- **Gauss's formula `0 + 1 + … + n = n(n + 1)/2`:** pair the first and last numbers (0 + n), the second and second-to-last (1 + (n - 1)), and so on. Each pair adds to `n`, and there are `(n + 1) / 2` pairs. Why it helps: the full total in one step. Analogy: a staircase of blocks, and a second staircase flipped upside down on top of it, makes a neat rectangle `n` by `n + 1`.
- **"Expected minus actual":** when you know what the whole should be, the missing piece is the gap. Why it helps: no searching at all. Analogy: a jigsaw box says 1000 pieces; you count 999, so one is missing.
- **Integer overflow:** an `int` holds up to about 2.1 billion. Going past that gives a wrong, often negative, number. Why it matters: always check the biggest possible total against the constraints. Here 50 million is safe.
- **XOR cancelling (`a ^ a = 0`):** the alternative trick. Pair each number with itself and only the missing one has no partner.
- **The `(int)` cast:** `nums.size()` gives an unsigned `size_t`. `(int)` turns it into a normal signed `int` so all our maths uses the same type and the compiler doesn't warn.

## 6. Code
```cpp
class Solution {
public:
    int missingNumber(vector<int>& nums) {
        int n = (int)nums.size();
        int expected = n * (n + 1) / 2;  // sum of 0..n (n <= 10^4, fits in int)
        int actual = 0;
        for (int x : nums) actual += x;  // sum of what we have
        return expected - actual;        // the gap is the missing number
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable from outside.
- `int missingNumber(vector<int>& nums) {`: takes the list by reference (`&`, no copy) and returns the missing number.
- `int n = (int)nums.size();`: the length of the list. The `(int)` cast changes the unsigned size into a plain `int`.
- `int expected = n * (n + 1) / 2;  // sum of 0..n (n <= 10^4, fits in int)`: the total the list would have with nothing missing. We multiply first, then divide; `n × (n + 1)` is always even, so the division is exact.
- `int actual = 0;`: running total of the numbers we really have.
- `for (int x : nums) actual += x;  // sum of what we have`: add each number to `actual`.
- `return expected - actual;        // the gap is the missing number`: what should be there minus what is there.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`nums = [3, 0, 1]`)
`n = 3`, so `expected = 3 × 4 / 2 = 6` (that's `0 + 1 + 2 + 3`).

| Step | x | actual after |
|---|---|---|
| start | - | 0 |
| 1 | 3 | 3 |
| 2 | 0 | 3 |
| 3 | 1 | 4 |

Answer: `6 - 4 = 2`.

Second check with `nums = [0, 1]`: `n = 2`, `expected = 3`, `actual = 1`, answer `2`. This is the case where the top number `n` itself is missing.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (search each k) | O(n²) | O(1) | n + 1 searches of n numbers |
| Sort, find first gap | O(n log n) | O(1) to O(log n) | sorting dominates |
| Boolean "seen" array | O(n) | O(n) | one pass, but n + 1 flags |
| Sum formula (ours) | O(n) | O(1) | one pass, two ints |
| XOR | O(n) | O(1) | same speed, never overflows |

No time-vs-memory trade-off: the sum trick is the fastest and the smallest. XOR is the safer choice only if the range were big enough to overflow.

## 10. Tricky parts
- **The range is `0..n`, not `0..n-1`** and not `1..n`. That's why `n` itself can be the answer.
- **Use `n = nums.size()`**, not the biggest number in the list. If `n` is missing, the biggest number is `n - 1`, and you'd get the wrong total.
- **Overflow:** fine here, but in a variant with millions of numbers, use `long long` or XOR.

## 11. Common mistakes
- Using `n * (n - 1) / 2` (forgetting that the range includes `n`).
- Finding the maximum value and using that as `n`.
- Writing `n * (n + 1) / 2` with `n` as an unsigned `size_t` and then subtracting, which can give strange results; casting to `int` keeps it simple.
- Sorting first: correct, but slower than needed.

## 12. Pattern
**Math shortcut: expected total minus actual total** (and its cousin, **XOR cancelling**). Same "pairs cancel" idea as Day 7's 136. Single Number.

Other problems that use it:
- 136. Single Number (XOR)
- 645. Set Mismatch (sum and sum of squares, or marking)
- 1539. Kth Missing Positive Number (gap counting)
- 287. Find the Duplicate Number (a harder cousin)
- 41. First Missing Positive (Hard, index-marking version)

## 13. Memory trick
**"Know the full bill, subtract what you paid."**

Picture a canteen bill that should come to ₹55 for sweets 0 to 10. You count the coins in the tray and find ₹48. You don't search for anything; the missing ₹7 tells you which sweet wasn't paid for.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "n distinct numbers from 0 to n, one is missing. Return it. Can n itself be missing? Is there always exactly one?" (Yes and yes.)
2. **Brute force first:** "Check each number from 0 to n by searching: O(n²)."
3. **Spot the waste:** "I'm searching over and over. A seen-array makes it O(n) but uses O(n) memory."
4. **The improvement:** "I know the full total is n(n + 1)/2. Subtract the actual sum; the gap is the answer. O(n) time, O(1) memory."
5. **Overflow:** "Max total is about 50 million, which fits in int. For bigger ranges I'd use long long or XOR, since XOR can't overflow." Saying this unprompted is a big plus.
6. **Edge cases:** `[0]` gives 1, `[1]` gives 0, the top number missing (`[0, 1]` gives 2).
7. **What interviewers look for:** knowing two O(1)-memory tricks (sum and XOR) and choosing between them with a reason. They also often follow up with "what if the numbers weren't distinct?", where the sum trick breaks.
