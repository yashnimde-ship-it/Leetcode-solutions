# 319. Bulb Switcher (Medium) · Daily Question, 2026-12-24

## 1. Problem in simple words
There are `n` bulbs in a row, numbered 1 to `n`, and all start **off**. You do `n` rounds:
- Round 1: switch every bulb (all turn on).
- Round 2: toggle every 2nd bulb (2, 4, 6, ...).
- Round 3: toggle every 3rd bulb (3, 6, 9, ...).
- ...
- Round `i`: toggle every `i`-th bulb.
- Round `n`: toggle only bulb `n`.

"Toggle" means: on becomes off, off becomes on. Return how many bulbs are **on** at the end. `n` can be up to 1,000,000,000 (one billion).

## 2. Example
`n = 3`:
- Start: [off, off, off]
- Round 1 (every bulb): [on, on, on]
- Round 2 (bulb 2): [on, off, on]
- Round 3 (bulb 3): [on, off, off]

Answer: `1`. Also `n = 0` → `0`, and `n = 1` → `1`.

## 3. Brute force
Simulate every round exactly as described.

Steps:
- Make a list of `n + 1` bulbs, all off (we skip slot 0 so bulb numbers match slots).
- For each round `i` from 1 to `n`, toggle bulbs `i, 2i, 3i, ...`.
- Count the bulbs that are on.

```cpp
vector<bool> on(n + 1, false);
for (int i = 1; i <= n; i++)
    for (int j = i; j <= n; j += i)
        on[j] = !on[j];
int count = 0;
for (int j = 1; j <= n; j++) count += on[j];
return count;
```
- `vector<bool> on(n + 1, false);`: one true/false value per bulb, all starting false (off).
- `for (int i = 1; i <= n; i++)`: each round `i`.
- `for (int j = i; j <= n; j += i)`: in round `i`, visit bulbs `i, 2i, 3i, ...` by jumping `i` each time.
- `on[j] = !on[j];`: `!` flips true to false and false to true. That's the toggle.
- `int count = 0;`: how many bulbs are on.
- `for (int j = 1; j <= n; j++) count += on[j];`: a `true` counts as 1, `false` as 0.
- `return count;`: the answer.

**Why it's far too slow:** round `i` touches `n / i` bulbs, so the total is n/1 + n/2 + n/3 + ... + n/n, which is about n × ln(n). For one billion bulbs, that's around 20 billion toggles, and the list itself needs a billion slots of memory. It would never finish in time or fit in LeetCode's memory.

Analogy: to find out how many lights in a huge stadium are on after a strange game, you actually walk the stadium a billion times flipping switches, instead of thinking about which lights end up on.

## 4. Optimized logic
**Think about one bulb at a time: how many times is bulb `k` toggled?**

Bulb `k` is toggled in round `i` exactly when `i` divides `k` (`k % i == 0`). So the number of toggles equals the **number of divisors** of `k`.
- Bulb 6: divisors 1, 2, 3, 6 → 4 toggles → ends **off**.
- Bulb 9: divisors 1, 3, 9 → 3 toggles → ends **on**.

A bulb that starts off ends **on** only if it's toggled an **odd** number of times.

**Which numbers have an odd number of divisors?** Divisors come in pairs: if `d` divides `k`, so does `k / d`. For 12: (1, 12), (2, 6), (3, 4). Pairs always give an even count. The only way to get an odd count is when a pair is the same number twice, `d = k / d`, which means `d × d = k`. That happens only when `k` is a **perfect square** (1, 4, 9, 16, ...). For 9, the pair (3, 3) counts once.

So the answer is: **how many perfect squares are there from 1 to n?** Those are 1², 2², ..., m², where m is the largest whole number with m² ≤ n. That `m` is `floor(sqrt(n))`.

Steps:
- Return `(int)sqrt(n)`.

Why this helps:
- **Runtime:** one square root, O(1). From 20 billion steps to one.
- **Memory:** no list at all, O(1).
- **Is `sqrt` with a `double` exact enough?** Yes for this range. `n` ≤ 10⁹ is stored exactly in a `double`, and for perfect squares like 31622² the square root comes out exactly 31622. For non-squares, the answer is far enough from a whole number that cutting off the decimals gives the right floor. (Our tests checked every `n` up to 1000 against the simulation, plus the values around 31622² and 31623², and 10⁹ itself.)

Analogy: each bulb is like a person shaking hands with "partners" (its divisors), who always come in pairs. Everyone ends with an even number of handshakes and the light off, except the perfect squares, who have one partner who is their own "mirror" (like 3 for 9), giving an odd count and leaving the light on.

## 5. Key concepts
- **Counting toggles instead of simulating:** a light's final state depends only on how many times it was toggled, odd or even. Analogy: if you flip a coin over an even number of times, it lands back the way it started.
- **Divisors:** `d` is a divisor of `k` if `k % d == 0`. Bulb `k` is toggled once per divisor.
- **Divisor pairs:** divisors come in pairs `(d, k / d)`. Analogy: arranging `k` chairs into a rectangle. A 2 × 6 rectangle and a 6 × 2 rectangle are a pair; only a perfect square has a "square" arrangement that pairs with itself.
- **Perfect squares:** numbers like 1, 4, 9, 16. Only they have an odd number of divisors.
- **Counting squares up to n:** the squares ≤ n are 1², 2², ..., m², where m = floor(√n). So there are exactly floor(√n) of them. Example: n = 10 has squares 1, 4, 9, and √10 ≈ 3.16 → 3.
- **`(int)` cast:** turning a `double` like `3.16` into an `int` drops the decimal part, giving `3`. That's the "floor" for positive numbers.
- **Math first, code second:** when the input can be a billion, look for a formula. A loop over a billion items is already too slow for most problems.

## 6. Code
```cpp
class Solution {
public:
    int bulbSwitch(int n) {
        return (int)sqrt((double)n);   // only perfect-square bulbs end up on
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable by LeetCode.
- `int bulbSwitch(int n) {`: takes the number of bulbs and returns how many are on.
- `return (int)sqrt((double)n);   // only perfect-square bulbs end up on`: `(double)n` turns `n` into a decimal number so `sqrt` works on it. `sqrt` gives the square root, for example `sqrt(10.0)` ≈ `3.162`. `(int)` drops the decimal part, giving `3`, which is the count of perfect squares from 1 to `n`. For `n = 0`, `sqrt(0.0)` is `0`, so the answer is `0`.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run
**Why the formula is right, with `n = 10`:**

| Bulb k | Divisors | Count | Odd? | Final |
|---|---|---|---|---|
| 1 | 1 | 1 | yes | on |
| 2 | 1, 2 | 2 | no | off |
| 3 | 1, 3 | 2 | no | off |
| 4 | 1, 2, 4 | 3 | yes | on |
| 5 | 1, 5 | 2 | no | off |
| 6 | 1, 2, 3, 6 | 4 | no | off |
| 7 | 1, 7 | 2 | no | off |
| 8 | 1, 2, 4, 8 | 4 | no | off |
| 9 | 1, 3, 9 | 3 | yes | on |
| 10 | 1, 2, 5, 10 | 4 | no | off |

On: bulbs 1, 4, 9, so 3 bulbs.

**The code:** `sqrt(10.0)` ≈ `3.162`, `(int)` → `3`. Same answer.

For `n = 3`: `sqrt(3.0)` ≈ `1.732` → `1`, matching the example.

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (simulate) | O(n log n) | O(n) | about n × ln(n) toggles, one slot per bulb |
| Optimized (square root) | O(1) | O(1) | one `sqrt` call |

No trade-off: the formula is better on both. It's the only version that can handle n = 10⁹.

## 10. Tricky parts
- **Seeing the divisor idea:** the real work is noticing that "toggled in round i" means "i divides k". After that, the rest follows.
- **Why only squares:** divisors pair up as (d, k / d), and only a square has a pair where both are the same number.
- **n = 0:** no bulbs, answer 0. `sqrt(0)` handles it.
- **Floating-point worries:** for very large values (much bigger than this problem allows), a `double` square root can be off by one. Here `n` ≤ 10⁹, so it's safe. If you want to be extra careful, you can fix it with `while (m * m > n) m--;` using `long long`.

## 11. Common mistakes
- Simulating the rounds. It's correct for small `n` but times out (and runs out of memory) for large `n`.
- Counting all numbers with an even number of divisors instead of odd.
- Using `round(sqrt(n))` instead of cutting the decimals: for `n = 8`, `sqrt` ≈ 2.83 rounds to 3, but there are only 2 squares (1 and 4).
- Writing `sqrt(n) * sqrt(n) == n` checks in a loop over all bulbs: that's still O(n).

## 12. Pattern
**Math observation: count states by parity (odd/even) and divisor pairs.** When something is flipped over and over, only "odd or even number of flips" matters. When divisors are involved, think "pairs", with perfect squares as the exception.

Other problems that use it:
- 672. Bulb Switcher II (patterns of flips)
- 1375. Number of Times Binary String Is Prefix-Aligned
- 204. Count Primes (uses the same "multiples of i" loop as the brute force)
- 367. Valid Perfect Square
- 69. Sqrt(x)

## 13. Memory trick
**"Divisors dance in pairs; only squares have a solo dancer."**

Picture each bulb number as a dance party, and its divisors as dancers who always come in couples: for 12, (1, 12), (2, 6), (3, 4). Every couple flips the bulb twice, so it ends off. At a square's party, like 9, one dancer (3) is their own partner and dances solo. That one extra flip leaves the light on. So you just count the squares: √n.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "n bulbs start off, round i toggles every i-th bulb, and I return how many are on after n rounds. n can be up to 10⁹, so I can't even store the bulbs."
2. **Brute force:** "Simulating is about n log n toggles and O(n) memory. Fine for small n, impossible for 10⁹. So there must be a formula."
3. **Spot the waste:** "I don't care about the order of toggles, only how many times each bulb is toggled. Bulb k is toggled once for each divisor of k."
4. **The improvement:** "Divisors pair up as (d, k/d), so the count is even, unless k is a perfect square, where one pair is the same number twice. So only perfect squares end up on, and there are floor(√n) of them from 1 to n. That's O(1) time and space."
5. **Edge cases:** "n = 0 gives 0; n = 1 gives 1; n = 3 gives 1 (√3 ≈ 1.73). For n up to 10⁹, a double square root is exact enough; if I'm worried, I adjust with an integer check."
6. **What interviewers look for:** that you try small cases by hand (n = 1 to 10) and spot that 1, 4, 9 stay on; that you can **explain** why with divisor pairs, not just guess the pattern; and that you notice the input size rules out simulation. Saying "let me write out the first few cases" out loud is a great habit for maths-style problems.
