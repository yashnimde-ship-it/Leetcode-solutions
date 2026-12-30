# 191. Number of 1 Bits (Easy)

## 1. Problem in simple words
Computers store numbers in binary, a row of bits that are each 0 or 1. Given a positive integer `n`, return how many of its bits are 1. (This count is called the **Hamming weight** or **popcount**.) Here `1 <= n <= 2^31 - 1`.

It builds on Day 7's 136. Single Number, your first bit trick.

## 2. Example
- `n = 11` → binary `1011` → `3`
- `n = 128` → binary `10000000` → `1`
- `n = 2147483645` → binary `1111111111111111111111111111101` → `30`

## 3. Brute force
Look at every bit one by one, from the lowest to the highest. `n & 1` tells you whether the last bit is 1. Then shift `n` right by one place to bring the next bit to the end.

Steps:
- Start a counter at 0.
- While `n` is not 0:
  - Add `n & 1` to the counter.
  - Shift `n` right by 1.
- Return the counter.

```cpp
int hammingWeight(int n) {
    int count = 0;
    while (n) {
        count += n & 1;
        n >>= 1;
    }
    return count;
}
```
- `int hammingWeight(int n) {`: takes the number, returns the count.
- `int count = 0;`: no 1s counted yet.
- `while (n) {`: keep going while some bit is still 1 (a number is "true" if it isn't 0).
- `count += n & 1;`: `& 1` keeps only the last bit, which is 1 or 0; add it.
- `n >>= 1;`: shift every bit one place to the right; the last bit falls off.
- `}`: end of the loop.
- `return count;`: the total.
- `}`: end of the function.

**Why it's slower:** it takes one step per bit up to the highest 1, even when most bits are 0. For `n = 2^30` that's 31 steps to find a single 1. It's still fast (O(32)), but we can do better.

Analogy: to count the lit bulbs on a string of 31 fairy lights, you walk past every bulb, lit or not.

## 4. Optimized logic: Brian Kernighan's trick, `n & (n - 1)`
Subtracting 1 from a number flips its lowest 1 bit to 0 and turns all the 0s below it into 1s. So `n & (n - 1)` keeps everything above the lowest 1, and wipes out the lowest 1 itself.

```
n         = 1011 0100
n - 1     = 1011 0011
n & (n-1) = 1011 0000   ← the lowest 1 is gone
```

So each loop removes exactly one 1 bit. The number of loops equals the number of 1 bits.

Steps:
- Start a counter at 0.
- While `n` is not 0:
  - `n &= n - 1` (remove the lowest 1).
  - Add 1 to the counter.
- Return the counter.

Why this helps:
- **Runtime:** loops only as many times as there are 1 bits. For `n = 128` it loops once instead of 8 times. Worst case is 31 loops (all 1s).
- **Memory:** two ints, O(1).
- **Even faster in practice:** the built-in `__builtin_popcount(n)` (or C++20's `std::popcount` on an unsigned number) can use a single CPU instruction. It's worth mentioning in an interview, but interviewers usually want to see that you know the trick behind it, so we write the loop.

Analogy: instead of walking past every fairy light, you have a magic switch that jumps straight to the next lit bulb and turns it off. You count how many times you pressed it.

## 5. Key concepts
- **Binary:** numbers written with only 0 and 1. Each place is a power of 2 (1, 2, 4, 8, ...). `11 = 8 + 2 + 1 = 1011`. Analogy: a row of light switches, each worth double the one to its right.
- **Bitwise AND `&`:** compares two numbers bit by bit; the result has a 1 only where both have a 1. Why it matters: `n & 1` reads the last bit, and `n & (n - 1)` clears the lowest 1. Analogy: two stencils on top of each other; light gets through only where both have a hole.
- **Right shift `>>`:** moves all bits one place to the right, dropping the last one. Same as dividing by 2. Used in the brute force.
- **`n - 1` in binary:** the lowest 1 becomes 0, and everything below it becomes 1. This is the heart of the trick. Analogy: a car's odometer going from 1000 back to 0999.
- **`&=`:** shorthand. `n &= n - 1` means `n = n & (n - 1)`.
- **`while (n)`:** a number counts as false only when it's 0, so the loop stops when every 1 is gone.

## 6. Code
```cpp
class Solution {
public:
    int hammingWeight(int n) {
        int count = 0;
        while (n) {
            n &= n - 1;  // clears the lowest 1 bit
            ++count;     // one loop per 1 bit
        }
        return count;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function visible to LeetCode.
- `int hammingWeight(int n) {`: takes a positive `int` and returns how many 1 bits it has.
- `int count = 0;`: the counter starts at zero.
- `while (n) {`: repeat while at least one bit is still 1.
- `n &= n - 1;  // clears the lowest 1 bit`: `n - 1` flips the lowest 1 to 0 and the bits below it to 1; AND-ing with `n` keeps the higher bits and clears all of those, so exactly one 1 disappears. Because `n >= 1` here, `n - 1` never goes negative.
- `++count;     // one loop per 1 bit`: we just removed a 1, so count it.
- `}`: end of the loop.
- `return count;`: the number of 1s we removed, which is the answer.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`n = 11`, binary `1011`)
| Loop | n (binary) | n - 1 | n & (n - 1) | count |
|---|---|---|---|---|
| start | 1011 | | | 0 |
| 1 | 1011 | 1010 | 1010 | 1 |
| 2 | 1010 | 1001 | 1000 | 2 |
| 3 | 1000 | 0111 | 0000 | 3 |
| stop | 0000 | | | 3 |

Answer: `3`, in 3 loops. The brute force would also take 4 loops here, but for `n = 128` it takes 8 loops against Kernighan's 1.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (check every bit) | O(number of bits up to the highest 1), at most 31 | O(1) | one loop per bit |
| Kernighan `n & (n - 1)` (ours) | O(number of 1 bits), at most 31 | O(1) | one loop per 1 bit |
| `__builtin_popcount` | O(1), often one CPU instruction | O(1) | hardware does it |

All are tiny for 32-bit numbers. Kernighan's trick is the classic interview answer.

## 10. Tricky parts
- **Why `n & (n - 1)` works:** write a few numbers in binary and check by hand once. Seeing it is the easiest way to remember it.
- **Negative numbers:** in the original LeetCode version `n` was unsigned. Here it's a positive `int`, so the loop is safe. With a negative `int`, the brute force's `>>` would keep copying the sign bit and never reach 0; use `unsigned` in that case.
- **Don't confuse `&` with `&&`.** `&` works bit by bit; `&&` is the logical "and" for true/false.

## 11. Common mistakes
- Writing `n & n - 1` and worrying about order: it's fine here, because `-` happens before `&`. But adding brackets, `n & (n - 1)`, makes it clearer.
- Using `n % 2` and `n / 2`: it works but reads less clearly than bit operations, and is slower in some languages.
- Looping exactly 32 times always, even when the number is small.
- Using `&&` instead of `&`.

## 12. Pattern
**Bit manipulation: `n & (n - 1)` removes the lowest 1 bit.** It also tells you whether `n` is a power of two (`n & (n - 1) == 0`).

Other problems that use it:
- 231. Power of Two
- 338. Counting Bits (count bits for every number up to n)
- 461. Hamming Distance (popcount of `x ^ y`)
- 136. Single Number (XOR, from Day 7)

## 13. Memory trick
**"Minus one, AND it, one light goes out."**

Picture a row of lit and unlit bulbs. Every time you press "minus one, AND", the rightmost lit bulb switches off. Count the presses until the row is dark.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Count the 1s in the binary form of n. Is n always positive, or can it be negative or unsigned?"
2. **Brute force first:** "Check the last bit with `n & 1`, shift right, repeat. That's one step per bit, at most 32."
3. **Spot the waste:** "Most steps may look at zeros. I'd like to jump straight from one 1 to the next."
4. **The improvement:** "`n & (n - 1)` clears the lowest set bit. Loop until n is 0 and count the loops. Time is O(number of 1 bits), space O(1)." Then show `1011 → 1010 → 1000 → 0000` on paper.
5. **Mention the built-in:** "In production I'd use `std::popcount` or `__builtin_popcount`, which maps to a CPU instruction."
6. **Edge cases:** n = 1, a power of two (one loop), all 31 bits set (31 loops), negative input if the signature were different.
7. **What interviewers look for:** that you can explain why `n & (n - 1)` works, not only that you remember it, and that you know its second use (power-of-two check). Follow-up question you may get: "Count bits for every number from 0 to n" → 338. Counting Bits.
