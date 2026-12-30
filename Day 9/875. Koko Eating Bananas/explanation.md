# 875. Koko Eating Bananas (Medium)

## 1. Problem in simple words
Koko has `piles` of bananas and `h` hours before the guards come back. She picks an eating speed `k` (bananas per hour). Each hour she chooses one pile and eats `k` bananas from it; if the pile has fewer than `k`, she eats the whole pile and waits out the rest of that hour (she never moves to a second pile in the same hour). Find the **smallest** `k` that lets her finish every pile within `h` hours.

Constraints: up to 10,000 piles, each pile up to 1,000,000,000 bananas, and `piles.length <= h <= 1,000,000,000`.

A pile of `p` bananas takes `ceil(p / k)` hours (divide and round up).

## 2. Example
- `piles = [3, 6, 7, 11]`, `h = 8` → `4`. At speed 4: 1 + 2 + 2 + 3 = 8 hours. At speed 3: 1 + 2 + 3 + 4 = 10 hours, too slow.
- `piles = [30, 11, 23, 4, 20]`, `h = 5` → `30` (one pile per hour, so she must finish the biggest pile in one hour)
- `piles = [30, 11, 23, 4, 20]`, `h = 6` → `23`

## 3. Brute force
Try speeds 1, 2, 3, ... in order. For each speed, add up the hours. The first speed that fits in `h` hours is the answer.

Steps:
- For `k = 1, 2, 3, ...`:
  - `hours` = sum of `ceil(p / k)` over all piles.
  - If `hours <= h`, return `k`.

```cpp
int minEatingSpeed(vector<int>& piles, int h) {
    for (int k = 1; ; ++k) {
        long long hours = 0;
        for (int p : piles) hours += (p - 1) / k + 1;
        if (hours <= h) return k;
    }
}
```
- `int minEatingSpeed(vector<int>& piles, int h) {`: takes the piles (by reference, no copy) and the hour limit.
- `for (int k = 1; ; ++k) {`: try every speed, starting at 1. The empty middle part means "no stop condition here"; we stop with `return`.
- `long long hours = 0;`: total hours at this speed. It can be huge, so `long long`.
- `for (int p : piles) hours += (p - 1) / k + 1;`: add the hours for each pile, rounded up.
- `if (hours <= h) return k;`: the first speed that fits is the smallest one.
- `}`: end of the loop.
- `}`: end of the function.

**Why it's slow:** the answer can be as big as the largest pile, 1,000,000,000. Trying every speed means up to a billion speeds, each costing 10,000 additions. That's far too slow.

Analogy: to find the lowest gear that gets your bicycle up a hill in time, you try gear 1, gear 2, gear 3 ... one by one, riding the whole hill each time.

## 4. Optimized logic: binary search on the answer
Notice one fact: **if speed `k` is fast enough, every faster speed is also fast enough.** The answers look like this:

```
speed:  1  2  3  4  5  6 ...
fits?   no no no yes yes yes ...
```

So there's one point where "no" turns into "yes", and we want that point. When a list of answers is "all no, then all yes", **binary search** can find the switch point by halving the range each time, even though we're searching over speeds and not over an array.

Steps:
- The answer is between `lo = 1` and `hi = max(piles)` (at the biggest pile's size, each pile takes exactly one hour, and `h >= piles.length`, so it always fits).
- While `lo < hi`:
  - `mid` = middle of the range.
  - Count the hours at speed `mid`. Stop counting early as soon as it passes `h`.
  - If it fits (`hours <= h`), the answer is `mid` or smaller: `hi = mid`.
  - Otherwise the answer is bigger: `lo = mid + 1`.
- When `lo == hi`, that's the smallest speed that fits.

Why this helps:
- **Runtime:** a range of a billion speeds halves to one in about 30 steps (2^30 is about a billion). Each step costs at most n additions, so about 30 × 10,000 = 300,000 operations instead of trillions.
- **Early break:** once `hours > h` we already know `mid` is too slow, so we skip the rest of the piles. This often cuts the inner loop short.
- **Overflow-safe rounding up:** `(p - 1) / mid + 1` equals `ceil(p / mid)` for `p >= 1`, and unlike `(p + mid - 1) / mid` it can't overflow an `int` when both `p` and `mid` are near a billion.
- **Memory:** a few numbers, O(1). We don't sort or copy the piles.

Analogy: guessing a number between 1 and 1,000 with "higher" or "lower" hints. You never guess 1, 2, 3, ...; you guess 500, then 250 or 750, and find it in about 10 guesses.

## 5. Key concepts
- **Binary search on the answer:** instead of searching inside an array, you search over possible answers, using a yes/no test that changes only once. Why it helps: about 30 tests instead of a billion. Analogy: finding the lowest oven temperature that bakes a cake in 30 minutes; if 180° works, 200° works too, so you halve the temperature range each try.
- **Monotonic (one-way) condition:** "fast enough" never turns back into "too slow" as speed grows. Why it matters: binary search only works when this is true. Analogy: a tap; once the water is warm enough, opening the hot tap further keeps it warm enough.
- **Lower-bound search (`hi = mid` vs `lo = mid + 1`):** when `mid` works, keep it in the range (`hi = mid`), because it might be the answer. When it fails, throw it away (`lo = mid + 1`). The loop ends with `lo == hi` on the smallest working value.
- **Ceiling division:** `ceil(p / k)` without floating point is `(p - 1) / k + 1` for positive `p`. Integer division in C++ rounds down, so we adjust it. Analogy: 7 people and cars that seat 3 need 3 cars, not 2.
- **`long long`:** the total hours can reach 10,000 × 1,000,000,000 = 10^13 at speed 1, beyond an `int`'s limit of about 2.1 × 10^9.
- **`lo + (hi - lo) / 2`:** the middle without risk of `lo + hi` overflowing.
- **`*max_element(begin, end)`:** returns an iterator (a pointer-like position) to the largest element; the `*` reads its value.
- **`vector<int>& piles`:** the `&` passes the caller's vector itself, not a copy, which saves time and memory.

## 6. Code
```cpp
class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int lo = 1, hi = *max_element(piles.begin(), piles.end());  // answer lies in [1, biggest pile]
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;     // try this speed
            long long hours = 0;              // can pass 2^31, so long long
            for (int p : piles) {
                hours += (p - 1) / mid + 1;   // ceil(p / mid) without overflow
                if (hours > h) break;         // already too slow, stop counting
            }
            if (hours <= h) hi = mid;         // fast enough: try slower
            else lo = mid + 1;                // too slow: must go faster
        }
        return lo;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call the function.
- `int minEatingSpeed(vector<int>& piles, int h) {`: takes the piles by reference (no copy) and the hour limit; returns the smallest speed.
- `int lo = 1, hi = *max_element(piles.begin(), piles.end());  // answer lies in [1, biggest pile]`: the slowest possible speed is 1, and the biggest pile's size always works, so the answer is between them.
- `while (lo < hi) {`: keep halving while more than one candidate remains.
- `int mid = lo + (hi - lo) / 2;     // try this speed`: the middle speed, computed without overflow.
- `long long hours = 0;              // can pass 2^31, so long long`: hours needed at speed `mid`.
- `for (int p : piles) {`: look at each pile `p` in turn (a range-based for loop).
- `hours += (p - 1) / mid + 1;   // ceil(p / mid) without overflow`: hours for this pile, rounded up.
- `if (hours > h) break;         // already too slow, stop counting`: no need to add the rest; this speed has already failed.
- `}`: end of the pile loop.
- `if (hours <= h) hi = mid;         // fast enough: try slower`: `mid` works, so the answer is `mid` or smaller. Keep `mid` in the range.
- `else lo = mid + 1;                // too slow: must go faster`: `mid` fails, so every speed up to `mid` fails too.
- `}`: end of the binary search.
- `return lo;`: `lo == hi`, the smallest speed that fits.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`piles = [3, 6, 7, 11]`, `h = 8`)
Start: `lo = 1`, `hi = 11`.

| lo | hi | mid | hours per pile | total | fits? | new range |
|---|---|---|---|---|---|---|
| 1 | 11 | 6 | 1, 1, 2, 2 | 6 | yes | lo = 1, hi = 6 |
| 1 | 6 | 3 | 1, 2, 3, 4 | 10 (stops early at 10 > 8) | no | lo = 4, hi = 6 |
| 4 | 6 | 5 | 1, 2, 2, 3 | 8 | yes | lo = 4, hi = 5 |
| 4 | 5 | 4 | 1, 2, 2, 3 | 8 | yes | lo = 4, hi = 4 |

`lo == hi == 4`. Answer: `4`, found in 4 checks. Here the brute force would also need 4 tries (speeds 1, 2, 3, 4), but with a pile of a billion bananas it could need up to a billion tries, while binary search needs about 30.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (try every speed) | O(n · M), M = biggest pile (up to 10^9) | O(1) | one full pass per speed |
| Binary search on speed (ours) | O(n · log M), about 30 passes | O(1) | halves the speed range each pass |

`n` is the number of piles. No time-vs-memory trade-off: both use O(1) extra space, and the binary search is far faster.

## 10. Tricky parts
- **Overflow in the total:** use `long long` for `hours`.
- **Overflow in rounding up:** `(p + mid - 1) / mid` can pass 2^31 when `p` and `mid` are both near 10^9. `(p - 1) / mid + 1` can't.
- **`hi = mid`, not `mid - 1`:** `mid` might be the answer.
- **The upper bound:** `max(piles)` always works because `h >= piles.length`. You don't need to search higher.
- **Eating rule:** she can't start a second pile in the same hour, which is why each pile is rounded up on its own.

## 11. Common mistakes
- Using `p / k` (rounds down) and getting too few hours.
- Using `double` and `ceil`, which is slower and risks rounding errors.
- Writing `while (lo <= hi)` with `hi = mid`, which can loop forever.
- Starting `lo` at 0, which leads to dividing by zero.
- Storing the total hours in an `int`.

## 12. Pattern
**Binary search on the answer: "find the smallest value that passes a yes/no test that only changes once."** Ask yourself: "If I knew the answer, could I check it quickly?" If yes, and bigger answers keep passing, binary search the answer.

Other problems that use it:
- 1011. Capacity To Ship Packages Within D Days
- 410. Split Array Largest Sum (Hard)
- 1482. Minimum Number of Days to Make m Bouquets
- 2187. Minimum Time to Complete Trips
- 69. Sqrt(x)
- 35. Search Insert Position (lower bound on an array, from Day 4)

## 13. Memory trick
**"Guess a speed, count the hours, halve the range."**

Picture Koko with a speedometer from 1 to a billion. She sets the needle to the middle and eats in her head. Too slow? She throws away the left half of the dial. Fast enough? She throws away the right half. In about 30 flicks the needle lands on the slowest speed that still beats the guards.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Each hour she eats up to k bananas from one pile, so a pile takes ceil(p / k) hours. I want the smallest k with total hours at most h. Is h always at least the number of piles?" (Yes, so an answer always exists.)
2. **Brute force first:** "Try k = 1, 2, 3, ... until the total fits. That's up to max(piles) speeds, each O(n): too slow when piles are up to a billion."
3. **Spot the structure:** "If speed k works, any faster speed works. So the yes/no answers flip only once, and I can binary search for the flip."
4. **The improvement:** "Binary search k in [1, max pile]. For each mid, sum ceil(p / mid) with early exit. If it fits, hi = mid, else lo = mid + 1. O(n log M) time, O(1) space."
5. **Overflow care:** say out loud that you use `long long` for the sum and `(p - 1) / mid + 1` for rounding up. Interviewers notice this.
6. **Edge cases:** one pile, h equal to the number of piles (answer = max pile), h huge (answer = 1), piles of size 1.
7. **What interviewers look for:** recognising "binary search on the answer" (the main point of this problem), a correct lower-bound loop (`lo < hi`, `hi = mid`), and overflow safety. Naming similar problems like 1011. Capacity To Ship Packages shows you see the pattern.
