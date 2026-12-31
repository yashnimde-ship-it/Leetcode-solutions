# 338. Counting Bits (Easy)

## 1. Problem in simple words
You get a number `n`. For every number `i` from `0` to `n`, count how many `1`s are in its binary form. Return all those counts in a list of length `n + 1`.

`n` goes up to 100,000. The follow-up asks for O(n) time, without using a built-in "count bits" function.

It joins two things you've already met: bits (Day 9, 191. Number of 1 Bits) and dynamic programming (Day 7, 70. Climbing Stairs): reuse answers you already worked out.

## 2. Example
`n = 5` → `[0, 1, 1, 2, 1, 2]`

| i | binary | 1s |
|---|---|---|
| 0 | 0 | 0 |
| 1 | 1 | 1 |
| 2 | 10 | 1 |
| 3 | 11 | 2 |
| 4 | 100 | 1 |
| 5 | 101 | 2 |

`n = 2` → `[0, 1, 1]`

## 3. Brute force
A first idea: for every number, count its 1-bits from scratch, like in 191.

Steps:
- For each `i` from 0 to `n`:
  - Copy `i` into `x`, set `count = 0`.
  - While `x` isn't 0: add its last bit (`x & 1`) to `count`, then shift `x` right by one.
  - Store `count`.

```cpp
vector<int> countBits(int n) {
    vector<int> ans(n + 1);
    for (int i = 0; i <= n; ++i) {
        int x = i, count = 0;
        while (x) {
            count += x & 1;
            x >>= 1;
        }
        ans[i] = count;
    }
    return ans;
}
```
- `vector<int> countBits(int n) {`: the function; returns the list of counts.
- `vector<int> ans(n + 1);`: a list of `n + 1` zeros.
- `for (int i = 0; i <= n; ++i) {`: every number from 0 to `n`, including `n`.
- `int x = i, count = 0;`: a working copy of `i` and a counter.
- `while (x) {`: keep going while there are bits left.
- `count += x & 1;`: `x & 1` is 1 if the last bit is 1, else 0.
- `x >>= 1;`: drop the last bit (shift right).
- `}`: end of the bit loop.
- `ans[i] = count;`: store the count for `i`.
- `}`: end of the number loop.
- `return ans;`
- `}`: end of the function.

**Why it's slower:** each number takes up to 17 shifts (100,000 needs 17 bits), so about `17 × n` steps, O(n log n). It also never uses what it learned about smaller numbers.

Analogy: a shopkeeper who counts the coins in every jar from the start, even though each jar is the jar half its size plus at most one coin.

## 4. Optimized logic: reuse the count of `i / 2`
Shifting a number right by one (`i >> 1`, the same as `i / 2` rounded down) drops its last bit and keeps all the others. So:

**1s in `i` = 1s in `i >> 1` + the last bit of `i` (`i & 1`).**

Example: `5 = 101`. `5 >> 1 = 2 = 10`, which has 1 one. The last bit of 5 is 1. So 5 has 1 + 1 = 2 ones. ✓

Because `i >> 1` is always smaller than `i`, its answer is already in the list when we reach `i`. That's dynamic programming: build each answer from an earlier one.

Steps:
- Make `ans` with `n + 1` zeros (`ans[0] = 0` is correct already).
- For `i` from 1 to `n`: `ans[i] = ans[i >> 1] + (i & 1)`.
- Return `ans`.

Why this helps:
- **Runtime:** one tiny step per number, O(n), with no inner loop. Shifts and `&` are among the fastest things a CPU does.
- **Memory:** the only memory is the answer list itself, which we must return anyway. `vector<int> ans(n + 1)` allocates exactly the right size once, so there is no resizing, and we fill it in place.

Analogy: to know how many 1s are in 13 (`1101`), cover its last digit with your finger: you see `110`, which is 6, whose answer you wrote down earlier (2). Then add the digit under your finger (1). Answer: 3.

## 5. Key concepts
- **Binary numbers:** numbers written with only 0 and 1, where each place is worth double the one to its right (1, 2, 4, 8...). Analogy: a row of light switches, each switch worth twice the next.
- **Right shift `i >> 1`:** moves every bit one place right and drops the last one. It equals `i / 2` rounded down. Why it helps: it gives a smaller number with all the same bits except the last. Analogy: cutting the last digit off a phone number.
- **Bitwise AND `i & 1`:** keeps only the last bit, so it is 1 for odd numbers and 0 for even ones. Analogy: checking only the last switch in the row.
- **Dynamic programming (DP):** solving a problem by building each answer from smaller answers you stored earlier. Why it helps: no repeated work. Analogy: a times table on the wall, you look up 6×7 instead of counting again.
- **Exact-size vector:** `vector<int> ans(n + 1)` creates exactly `n + 1` ints set to 0. Why it helps: one allocation, no wasted space, no `push_back` resizing. Analogy: buying an egg box with exactly the number of slots you need.
- **Why not `__builtin_popcount`?** It's a compiler shortcut that counts bits in one instruction. It's also O(n) overall and works on LeetCode, but the follow-up asks you not to use it, and the DP idea is the lesson.

## 6. Code
```cpp
class Solution {
public:
    vector<int> countBits(int n) {
        vector<int> ans(n + 1);                // ans[0] = 0, exactly n + 1 slots
        for (int i = 1; i <= n; ++i)
            ans[i] = ans[i >> 1] + (i & 1);    // i's bits = bits of i/2, plus its last bit
        return ans;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects your answer in.
- `public:`: everything below can be called from outside the class (LeetCode's tester calls it).
- `vector<int> countBits(int n) {`: takes `n` and returns a list of `n + 1` counts.
- `vector<int> ans(n + 1);                // ans[0] = 0, exactly n + 1 slots`: the round brackets mean "make `n + 1` elements", all starting at 0. (Curly brackets `{n + 1}` would make a list with one element, the number `n + 1`, which is a classic mix-up.)
- `for (int i = 1; i <= n; ++i)`: fill every number from 1 to `n`. We skip 0 because `ans[0]` is already 0. `<=` because `n` itself is included.
- `ans[i] = ans[i >> 1] + (i & 1);    // i's bits = bits of i/2, plus its last bit`: look up the already-known answer for `i >> 1`, then add 1 if `i` is odd. The brackets around `i & 1` matter: in C++, `+` is done before `&`, so without them it would mean `ans[i >> 1] + i` and then `& 1`.
- `return ans;`: hand back the list. C++ moves it out instead of copying it.
- `}`: end of the function.
- `};`: end of the class. The semicolon is required after a class in C++.

## 8. Dry run (`n = 5`)
| i | binary | i >> 1 | ans[i >> 1] | i & 1 | ans[i] | ans so far |
|---|---|---|---|---|---|---|
| 0 | 0 | | | | 0 | [0] |
| 1 | 1 | 0 | 0 | 1 | 1 | [0, 1] |
| 2 | 10 | 1 | 1 | 0 | 1 | [0, 1, 1] |
| 3 | 11 | 1 | 1 | 1 | 2 | [0, 1, 1, 2] |
| 4 | 100 | 2 | 1 | 0 | 1 | [0, 1, 1, 2, 1] |
| 5 | 101 | 2 | 1 | 1 | 2 | [0, 1, 1, 2, 1, 2] |

Answer: `[0, 1, 1, 2, 1, 2]`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (count each number's bits) | O(n log n) | O(1) besides the answer | up to 17 shifts per number |
| `__builtin_popcount` per number | O(n) | O(1) besides the answer | one CPU instruction per number, but not allowed by the follow-up |
| DP with `i >> 1` (ours) | O(n) | O(1) besides the answer | one lookup, one shift, one `&` per number |

The answer list of `n + 1` ints is required output, so it isn't counted as extra.

## 10. Tricky parts
- **The list has `n + 1` entries,** from 0 to `n` inclusive. Using `n` gives the wrong size.
- **Brackets around `i & 1`.** Without them, operator order changes the meaning.
- **`ans[0] = 0`** must be set (the vector does it for us).
- **Another DP rule works too:** `ans[i] = ans[i & (i - 1)] + 1`, because `i & (i - 1)` removes the lowest 1-bit (Brian Kernighan's trick from 191). Same speed.

## 11. Common mistakes
- Writing `vector<int> ans{n + 1};` (one element) instead of `vector<int> ans(n + 1);`.
- Looping `i < n` and missing the last number.
- Writing `ans[i] = ans[i / 2] + i % 2;`: correct, but `>>` and `&` are the bit way of saying it and show you understand why it works.
- Using `push_back` without knowing the size: works, but may resize several times.

## 12. Pattern
**DP over numbers using bit relations: build each answer from a smaller number's answer.**

Other problems that use it or its tools:
- 191. Number of 1 Bits (Day 9: counting bits in one number)
- 70. Climbing Stairs (Day 7: each answer from earlier answers)
- 136. Single Number (Day 7: bit tricks with XOR)
- 190. Reverse Bits
- 231. Power of Two (uses `i & (i - 1)`)

## 13. Memory trick
**"Chop the last bit, look it up, add it back."**

Picture each number as a train of 0 and 1 carriages. Unhook the last carriage: the rest of the train is a smaller number you already counted in your notebook. Read its count, then add 1 if the carriage you unhooked was a 1.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "For every i from 0 to n, I return the number of 1-bits. The output has n + 1 entries."
2. **Brute force first:** "For each number, count its bits by shifting. That's O(n log n), about 17 steps per number for n up to 10^5."
3. **Spot the waste:** "i and i >> 1 share all bits except the last. I've already computed i >> 1, so I'm recounting the same bits."
4. **The improvement:** "ans[i] = ans[i >> 1] + (i & 1). One pass, O(n) time, no extra memory besides the output."
5. **Mention alternatives:** "ans[i] = ans[i & (i − 1)] + 1 also works. __builtin_popcount gives O(n) too, but the follow-up says not to use it, and the DP is the point."
6. **Edge cases:** n = 0 (answer `[0]`), small n like 1 and 2, the maximum n.
7. **What interviewers look for:** seeing the link between i and i / 2, explaining why the smaller answer is always ready (it's smaller, so it was filled earlier), correct operator brackets, and an exact-size output vector.
