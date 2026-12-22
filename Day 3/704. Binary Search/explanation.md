# 704. Binary Search (Easy)

## 1. Problem in simple words
You get a list of numbers `nums` that is already **sorted from small to big**, with no repeats, and a number `target`. Return the position (index) of `target` in the list, or `-1` if it isn't there. The catch: you must do it in **O(log n)** time, which means you are not allowed to just walk through every number.

## 2. Example
- `nums = [-1, 0, 3, 5, 9, 12]`, `target = 9` → `4`, because `nums[4]` is 9.
- `nums = [-1, 0, 3, 5, 9, 12]`, `target = 2` → `-1`, because 2 is not in the list.

## 3. Brute force
Check every position from left to right until you find `target`.

Steps:
- Look at `nums[0]`, then `nums[1]`, and so on.
- If one equals `target`, return its index.
- If you reach the end, return `-1`.

```cpp
for (int i = 0; i < (int)nums.size(); i++)
    if (nums[i] == target) return i;
return -1;
```
- `for (int i = 0; i < (int)nums.size(); i++)`: visit every index from the first to the last. `(int)` turns the size (which is an unsigned number) into a normal `int` so the comparison with `i` is clean.
- `if (nums[i] == target) return i;`: if this number is the one we want, stop and give back its position.
- `return -1;`: we checked everything and didn't find it.

**Why it's slow:** it can look at all `n` numbers, so it's O(n). That breaks the problem's rule of O(log n). It also ignores the best clue we have: the list is sorted.

Analogy: looking for the word "mango" in a dictionary by reading page 1, page 2, page 3... You'd never do that, because you know the words are in order.

## 4. Optimized logic
**Binary search: look at the middle, then throw away the half that can't contain the target.**

Steps:
- Keep a window `[lo, hi]` where the target could still be. At first it's the whole list: `lo = 0`, `hi = n - 1`.
- While the window isn't empty (`lo <= hi`):
  - Find the middle index `mid`.
  - If `nums[mid] == target`, we're done: return `mid`.
  - If `nums[mid] < target`, everything at `mid` and to its left is too small. Move `lo` to `mid + 1`.
  - Otherwise `nums[mid] > target`, everything at `mid` and to its right is too big. Move `hi` to `mid - 1`.
- If the window becomes empty, the target isn't there: return `-1`.

Why this helps:
- **Runtime:** each step cuts the window in half. With 10,000 numbers, that's at most about 14 steps (2¹⁴ = 16,384). O(log n) instead of O(n).
- **Memory:** just three integers (`lo`, `hi`, `mid`). No copies, no recursion, so O(1) extra space. A recursive version would use stack memory for every call, so the loop is better for LeetCode's memory chart.
- **`lo + (hi - lo) / 2` instead of `(lo + hi) / 2`:** both give the middle, but `lo + hi` can overflow when indexes are huge. Here it can't (n ≤ 10⁴), but writing it the safe way is a good habit interviewers notice.

Analogy: the "guess my number between 1 and 100" game. You say 50. "Too high." You say 25. "Too low." You say 37... Each guess halves what's left, so you win in about 7 guesses instead of up to 100.

## 5. Key concepts
- **Sorted order is a clue:** if the middle value is smaller than the target, every value to its left is also smaller. That lets us skip half the list with one comparison. Analogy: if the house numbers on a street go up, and house 40 is too low, you know houses 1 to 39 are too low too.
- **Search window `[lo, hi]`:** two indexes that mark where the answer can still be. We shrink it from both sides. Analogy: two bookmarks in a dictionary that you keep moving closer together.
- **Loop condition `lo <= hi`:** with `<=`, a window of exactly one element is still checked. If you wrote `<`, you'd skip the last candidate. Analogy: even if only one drawer is left, you still have to open it.
- **`mid + 1` and `mid - 1`:** we already checked `nums[mid]`, so the new window must not include it. If we wrote `lo = mid`, the window could stop shrinking and the loop would run forever.
- **Overflow-safe middle:** `lo + (hi - lo) / 2` never goes above `hi`, so it can never get bigger than an `int` can hold.
- **Pass by reference (`vector<int>&`):** we read LeetCode's list in place instead of copying all 10,000 numbers.

## 6. Code
```cpp
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size() - 1;   // search window [lo, hi]
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;        // middle, written this way to avoid overflow
            if (nums[mid] == target) return mid; // found it
            if (nums[mid] < target) lo = mid + 1; // target is in the right half
            else hi = mid - 1;                    // target is in the left half
        }
        return -1;                                // window became empty: not present
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects; it will create an object of it and call our function.
- `public:`: makes the function visible to LeetCode's tester. Without it, the function would be private and the call would fail to compile.
- `int search(vector<int>& nums, int target) {`: our function. It takes the sorted list and the number to find, and returns an `int` index. The `&` means "use LeetCode's own list", not a copy, so it costs no time or memory.
- `int lo = 0, hi = (int)nums.size() - 1;`: the window starts as the whole list. `lo` is the first index, `hi` is the last. `nums.size()` returns an unsigned number, so `(int)` converts it to a normal integer before subtracting 1.
- `while (lo <= hi) {`: keep going as long as the window has at least one number in it.
- `int mid = lo + (hi - lo) / 2;`: the middle of the window. `(hi - lo) / 2` is half the window's width, and adding it to `lo` lands in the middle. Integer division rounds down.
- `if (nums[mid] == target) return mid;`: the middle number is the target, so we return its index right away (early return, no extra work).
- `if (nums[mid] < target) lo = mid + 1;`: the middle is too small, so the target can only be to the right. Move the left edge just past `mid`.
- `else hi = mid - 1;`: otherwise the middle is too big, so the target can only be to the left. Move the right edge just before `mid`.
- `}`: end of the `while` loop.
- `return -1;`: the window shrank to nothing without finding the target, so it isn't in the list.
- `}`: end of the function.
- `};`: end of the class. In C++, a class ends with `};`, including the semicolon.

## 8. Dry run (`nums = [-1, 0, 3, 5, 9, 12]`, `target = 9`)
| Step | lo | hi | mid | nums[mid] | Decision |
|---|---|---|---|---|---|
| 1 | 0 | 5 | 2 | 3 | 3 < 9, so `lo = 3` |
| 2 | 3 | 5 | 4 | 9 | equal, return 4 |

Answer: `4`. Only 2 looks instead of 5.

With `target = 2`:
| Step | lo | hi | mid | nums[mid] | Decision |
|---|---|---|---|---|---|
| 1 | 0 | 5 | 2 | 3 | 3 > 2, so `hi = 1` |
| 2 | 0 | 1 | 0 | -1 | -1 < 2, so `lo = 1` |
| 3 | 1 | 1 | 1 | 0 | 0 < 2, so `lo = 2` |
| end | 2 | 1 | | | `lo > hi`, return -1 |

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force | O(n) | O(1) | may look at every number |
| Optimized | O(log n) | O(1) | window halves each step; three integers |

No time-vs-memory trade-off: the loop version is best on both. (A recursive binary search is also O(log n) time but uses O(log n) stack memory.)

## 10. Tricky parts
- **`<=` in the loop:** a one-element window (`lo == hi`) still needs checking.
- **Moving past `mid`:** always `mid + 1` or `mid - 1`, never just `mid`, or the loop can get stuck forever on two elements.
- **Empty answer:** when the target is smaller than everything, `hi` goes to `-1`; when it's bigger than everything, `lo` goes to `n`. Both end the loop safely.

## 11. Common mistakes
- Writing `while (lo < hi)` and missing the last candidate.
- Writing `lo = mid` or `hi = mid` and getting an infinite loop.
- Using `(lo + hi) / 2` in languages or problems where indexes are huge (overflow).
- Forgetting that the list must be sorted for binary search to work.
- Calling `find()` or a plain loop, which is O(n) and breaks the problem's rule.

## 12. Pattern
**Binary search on a sorted range.** Also used in:
- 35. Search Insert Position
- 278. First Bad Version
- 74. Search a 2D Matrix
- 33. Search in Rotated Sorted Array
- 875. Koko Eating Bananas ("binary search on the answer")

## 13. Memory trick
**"Look in the middle, throw away half."**
Picture yourself opening a thick dictionary right in the middle, seeing "K" when you want "M", and tearing off the whole left half of the book and tossing it over your shoulder. Then you open the remaining half in its middle and tear again, until one page is left.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "The array is sorted ascending with unique values. I return the index of target, or -1. I need O(log n)."
2. **Brute force:** "A linear scan works in O(n), but it ignores that the array is sorted, and the problem asks for O(log n)."
3. **Spot the waste:** "One comparison with the middle tells me which half can't have the target, so scanning that half is wasted."
4. **The improvement:** "Binary search with `lo` and `hi`. Compare with the middle, move one edge past it. O(log n) time, O(1) space, iterative so no recursion stack."
5. **Edge cases:** "One element; target smaller than all; target bigger than all; target at index 0 or n−1."
6. **What interviewers look for:** a bug-free loop on the first try. Say out loud why the condition is `lo <= hi` and why you use `mid ± 1`. Mention the overflow-safe middle. Then they often ask a variation: "return where it would be inserted" (problem 35: return `lo` at the end) or "the array is rotated" (problem 33).
