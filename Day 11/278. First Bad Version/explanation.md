# 278. First Bad Version (Easy) · Daily Question, 2027-01-01

## 1. Problem in simple words
A product has versions `1, 2, …, n`. At some point one version was bad, and **every version after it is bad too**. You can call `isBadVersion(v)`, which LeetCode provides, to ask whether version `v` is bad. Find the **first** bad version, using as few calls as possible.

`n` can be as large as 2³¹ − 1 (about 2.1 billion), the biggest `int`. This is binary search again, like 704. Binary Search and 35. Search Insert Position, but on a yes/no question instead of an array.

## 2. Example
```
n = 5, first bad = 4

version:        1     2     3     4     5
isBadVersion:  false false false true  true

isBadVersion(3) → false
isBadVersion(5) → true
isBadVersion(4) → true     → answer 4

n = 1, first bad = 1  → answer 1
```
The key shape: all `false`, then all `true`. You're looking for the border.

## 3. Brute force
A first idea: ask about versions one by one from the start, and return the first bad one.

Steps:
- For `v` from 1 to `n`: if `isBadVersion(v)`, return `v`.

```cpp
int firstBadVersion(int n) {
    for (int v = 1; v < n; v++)
        if (isBadVersion(v)) return v;
    return n;
}
```
- `int firstBadVersion(int n) {`: takes the number of versions.
- `for (int v = 1; v < n; v++)`: check versions 1, 2, 3, … up to `n - 1`. Stopping before `n` avoids `v++` overflowing when `n` is the largest `int`.
- `if (isBadVersion(v)) return v;`: the first `true` is the answer.
- `return n;`: if none of the earlier ones was bad, the first bad one must be `n` (there is always a bad version).
- `}`: end.

**Why it's slow:** if the first bad version is near 2 billion, that's about 2 billion API calls, which is far too slow: O(n).

Analogy: a long line of dominoes where everything after some point has fallen. To find the first fallen one, you walk from the very start, looking at every single domino.

## 4. Optimized logic: binary search for the border
Keep a window `[lo, hi]` that surely contains the first bad version. Start with `[1, n]`. Look at the middle version `mid`:
- If `mid` is **bad**, the first bad is `mid` or earlier: `hi = mid` (keep `mid`, it might be the answer).
- If `mid` is **good**, the first bad is after it: `lo = mid + 1`.

Stop when `lo == hi`; that version is the answer.

Steps:
- `lo = 1`, `hi = n`.
- While `lo < hi`: `mid = lo + (hi - lo) / 2`; if `isBadVersion(mid)`, `hi = mid`, else `lo = mid + 1`.
- Return `lo`.

Why `mid = lo + (hi - lo) / 2` and not `(lo + hi) / 2`: with `lo` and `hi` both near 2 billion, `lo + hi` is bigger than the largest `int` and **overflows** into a wrong (negative) number. `hi - lo` never overflows, and adding half of it to `lo` stays within `[lo, hi]`.

Why this helps:
- **Runtime:** each call halves the window, so at most about 31 calls for n = 2.1 billion: O(log n). This is also what "as few calls as possible" means.
- **Memory:** three `int`s, O(1). No recursion, no arrays.

Analogy: the "guess my number" game. You guess the middle, the friend says "too high" or "too low", and you throw away half the numbers each time. Thirty-one guesses are enough for any number up to two billion.

## 5. Key concepts
- **Monotonic yes/no (false…false true…true):** once it's bad, it stays bad. Why it helps: it's what makes binary search possible; looking at one spot tells you which half to throw away. Analogy: a street where every house after a certain number is painted red.
- **Binary search on the answer:** we're not searching an array; we're searching the numbers 1…n using a question. Why it helps: the same halving idea works on any monotonic question (you saw this in 875. Koko Eating Bananas). Analogy: guessing a number with "higher/lower" hints.
- **The `lo < hi` + `hi = mid` form (lower-bound search):** keeps `mid` in the window when it might be the answer, and ends with `lo == hi` on the answer. Why it helps: no extra "answer" variable and no off-by-one at the end. Analogy: narrowing a suspect list down to one name.
- **Overflow-safe middle:** `lo + (hi - lo) / 2`. Why it matters: `n` can be `INT_MAX` here, so `(lo + hi) / 2` really does break. Analogy: measuring half the gap between two friends instead of adding up their distances from the far-away start.
- **API provided by LeetCode:** `isBadVersion` is already defined for you; the top comment in the code just reminds you it exists. Why it matters: you call it, you don't write it.

## 6. Code
```cpp
// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int lo = 1, hi = n;                     // the answer is somewhere in [lo, hi]
        while (lo < hi) {                       // stop when the window is one version
            int mid = lo + (hi - lo) / 2;       // middle, written so it can't overflow int
            if (isBadVersion(mid)) hi = mid;    // mid is bad: the first bad is mid or earlier
            else lo = mid + 1;                  // mid is good: the first bad is after mid
        }
        return lo;                              // lo == hi: the first bad version
    }
};
```

## 7. Code explanation, line by line
- `// The API isBadVersion is defined for you.`: LeetCode's own comment: the function exists before your code runs.
- `// bool isBadVersion(int version);`: how it looks: give it a version number, get back `true` (bad) or `false` (good).
- (empty line): spacing.
- `class Solution {`: the class LeetCode expects.
- `public:`: the function below is callable by LeetCode.
- `int firstBadVersion(int n) {`: takes the number of versions and returns the first bad one.
- `int lo = 1, hi = n;                     // the answer is somewhere in [lo, hi]`: the search window covers every version.
- `while (lo < hi) {                       // stop when the window is one version`: keep halving while more than one candidate is left.
- `int mid = lo + (hi - lo) / 2;       // middle, written so it can't overflow int`: the middle of the window. Integer division rounds down, so `mid` is always less than `hi`, which guarantees the window shrinks every time.
- `if (isBadVersion(mid)) hi = mid;    // mid is bad: the first bad is mid or earlier`: keep the left half, including `mid`.
- `else lo = mid + 1;                  // mid is good: the first bad is after mid`: keep the right half, excluding `mid`.
- `}`: end of the loop.
- `return lo;                              // lo == hi: the first bad version`: the window has shrunk to one version, the answer.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`n = 5`, first bad = 4)
| lo | hi | mid | isBadVersion(mid) | change |
|---|---|---|---|---|
| 1 | 5 | 3 | false | lo = 4 |
| 4 | 5 | 4 | true | hi = 4 |
| 4 | 4 | | loop ends | return 4 |

Two API calls instead of four.

For `n = 2147483647` with the first bad version also `2147483647`: `lo` climbs toward `hi` in about 31 steps, and `lo + (hi - lo) / 2` never goes past `hi`, so nothing overflows.

## 9. Complexity
| Version | Time (API calls) | Extra space | Why |
|---|---|---|---|
| Brute force (check 1, 2, 3, …) | O(n), up to ~2.1 billion | O(1) | one call per version |
| Binary search (ours) | O(log n), at most ~31 | O(1) | halves the window each call |

No time-vs-memory trade-off: the fast version also uses constant memory. A recursive binary search would use O(log n) stack space for nothing, so the loop is better.

## 10. Tricky parts
- **Overflow in the middle calculation** when `n` is near `INT_MAX`.
- **`hi = mid`, not `hi = mid - 1`:** a bad `mid` might be the first bad one.
- **`lo < hi`, not `lo <= hi`,** with this update style. With `<=`, once `lo == hi` and that version is bad, `hi = mid` changes nothing and the loop never ends.
- **`n = 1`:** the loop doesn't run and the answer is 1.

## 11. Common mistakes
- `int mid = (lo + hi) / 2;`: overflows and gives a wrong or negative `mid` on big inputs (a very common "Time Limit Exceeded" or wrong answer on this exact problem).
- Mixing the two binary search styles, like `while (lo <= hi)` with `hi = mid`: infinite loop.
- Returning `mid` instead of `lo` after the loop.
- Starting `lo` at 0: versions start at 1.
- Calling `isBadVersion` twice on the same `mid` (once in a condition, again to store it): wastes calls.

## 12. Pattern
**Binary search for the first `true` (lower bound on a monotonic condition).**

Other problems that use it:
- 704. Binary Search and 35. Search Insert Position
- 875. Koko Eating Bananas (binary search on the answer)
- 153. Find Minimum in Rotated Sorted Array
- 374. Guess Number Higher or Lower
- 34. Find First and Last Position of Element in Sorted Array
- 1011. Capacity To Ship Packages Within D Days

## 13. Memory trick
**"Bad? Keep it and look left. Good? Skip it and look right."**

Picture a row of two billion light bulbs that are all off up to some point and all on after it. You stand in the middle and look: if the bulb is on, the switch-on point is here or to your left, so you walk left and keep this bulb in view; if it's off, the point is to your right, so you walk past it. Each look halves your walk, and after about 31 looks you're standing on the first bulb that's on.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Versions go good, good, …, bad, bad. I need the first bad one with the fewest calls. Is there always at least one bad version?" (Yes.) "How big can n be?" (Up to INT_MAX.)
2. **Brute force first:** "Check each version from 1 upward: O(n) calls, too many for 2 billion."
3. **Spot the waste:** "The answers are sorted, all false then all true, so one call at any point tells me which half holds the border."
4. **The improvement:** "Binary search with `lo < hi`: if `mid` is bad, `hi = mid`; else `lo = mid + 1`; return `lo`. O(log n) calls, O(1) space."
5. **Edge cases:** n = 1, first version bad, last version bad, n = INT_MAX (hence the overflow-safe middle).
6. **Say the overflow point out loud:** "I'll compute `mid` as `lo + (hi - lo) / 2` because `lo + hi` can exceed INT_MAX." Interviewers often wait to see if you mention it.
7. **What interviewers look for:** recognizing the monotonic yes/no shape, a loop that always terminates, not losing a candidate answer (`hi = mid`), and the overflow-safe middle.
