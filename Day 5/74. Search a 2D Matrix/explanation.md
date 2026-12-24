# 74. Search a 2D Matrix (Medium)

## 1. Problem in simple words
You get a grid of numbers `matrix` with `m` rows and `n` columns, and a number `target`. The grid has two rules:
- Each row is sorted from small to big.
- The first number of each row is bigger than the last number of the row above.

Return `true` if `target` is in the grid, `false` otherwise. The problem asks for O(log(m × n)) time.

## 2. Example
```
matrix = [[ 1,  3,  5,  7],
          [10, 11, 16, 20],
          [23, 30, 34, 60]]
```
- `target = 3` → `true`.
- `target = 13` → `false` (it would sit between 11 and 16, but it isn't there).

## 3. Brute force
Look at every cell one by one.

Steps:
- For each row, for each number in that row, check if it equals `target`.
- If you find it, return `true`. If you finish the grid, return `false`.

```cpp
for (const auto& row : matrix)
    for (int x : row)
        if (x == target) return true;
return false;
```
- `for (const auto& row : matrix)`: visit each row. `auto` lets the compiler figure out the type (`vector<int>`), `&` avoids copying the row, and `const` promises we won't change it.
- `for (int x : row)`: visit each number in the row.
- `if (x == target) return true;`: found it, stop right away.
- `return false;`: we checked every cell and didn't find it.

**Why it's slow:** it checks up to m × n cells, so O(m × n) time. It completely ignores that the grid is sorted. With 100 × 100 = 10,000 cells, that's up to 10,000 checks, when binary search needs about 14.

Analogy: looking for a word in a dictionary by reading every page from the first. The dictionary is in order, so that's a waste.

## 4. Optimized logic
**Read the grid row after row and it's one long sorted list.** Because each row is sorted and each row starts above where the last one ended, writing the rows one after another gives:

`1, 3, 5, 7, 10, 11, 16, 20, 23, 30, 34, 60`

So we can do a normal binary search (Day 3's 704) on positions `0` to `m*n - 1` of this imaginary list, without building it. To read position `mid` of the imaginary list:
- **row** = `mid / n` (how many full rows come before it),
- **column** = `mid % n` (how far into that row it is).

Steps:
- `lo = 0`, `hi = m*n - 1`.
- While `lo <= hi`: take `mid`, read `v = matrix[mid / n][mid % n]`.
- If `v == target`, return `true`.
- If `v < target`, the target can only be to the right: `lo = mid + 1`.
- Otherwise it can only be to the left: `hi = mid - 1`.
- If the range becomes empty, return `false`.

Why this helps:
- **Runtime:** each step throws away half of what's left, so O(log(m × n)) steps. For a 100 × 100 grid, that's at most 14 looks.
- **Memory:** we never build the flat list; we only turn a position into (row, column) on the fly. O(1) extra space.
- **One binary search instead of two:** another correct way is to binary search for the row first, then inside the row. It has the same O(log m + log n) = O(log(m × n)) time. The one-search version is shorter and has fewer chances for off-by-one mistakes. Its only cost is one division and one remainder per step, which is tiny next to the work saved.

Analogy: a block of flats where flat numbers keep going up from floor to floor (floor 0 has flats 0–3, floor 1 has 4–7, and so on). To find flat 9, you don't walk every corridor. You know it's on floor 9 / 4 = 2, door 9 % 4 = 1. Binary search just keeps guessing the middle flat and asking "higher or lower?"

## 5. Key concepts
- **Binary search:** in a sorted list, look at the middle; if it's too small, the answer is to the right, if too big, to the left. Each look halves the search space. Analogy: guessing a number between 1 and 100 by always guessing the middle and hearing "higher" or "lower".
- **Treating a 2D grid as a 1D list:** position `k` in the flat list is row `k / n`, column `k % n`. Analogy: seat numbers in a cinema with `n` seats per row. Seat 13 with 4 seats per row is in row 3 (13 / 4), seat 1 (13 % 4), counting from 0.
- **Integer division `/` and remainder `%`:** with ints, `9 / 4` is `2` (the decimal part is dropped) and `9 % 4` is `1` (what's left over).
- **`lo + (hi - lo) / 2`:** the safe way to find the middle. `(lo + hi) / 2` can overflow when both are huge; this form can't. Here the numbers are small, but it's a good habit.
- **Search space as `lo..hi` (both included):** the loop runs while `lo <= hi`. When `lo > hi`, there's nothing left to check.

## 6. Code
```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        const int m = matrix.size(), n = matrix[0].size();
        int lo = 0, hi = m * n - 1;              // pretend the matrix is one sorted list of m*n numbers
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            int v = matrix[mid / n][mid % n];    // list position -> (row, column)
            if (v == target) return true;
            if (v < target) lo = mid + 1;        // target is to the right
            else hi = mid - 1;                   // target is to the left
        }
        return false;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable by LeetCode.
- `bool searchMatrix(vector<vector<int>>& matrix, int target) {`: returns `true`/`false`. `vector<vector<int>>` is a list of rows, each row a list of ints. `&` means we use LeetCode's grid directly, without copying it (copying would cost O(m × n) time and memory).
- `const int m = matrix.size(), n = matrix[0].size();`: number of rows and columns. `const` means they never change. The grid always has at least one row and one column, so `matrix[0]` is safe.
- `int lo = 0, hi = m * n - 1;`: the search range covers every position in the imaginary flat list, from the first (0) to the last (m*n - 1). At most 100 × 100 = 10,000, so `int` is plenty.
- `while (lo <= hi) {`: keep searching while there's at least one position left.
- `int mid = lo + (hi - lo) / 2;`: the middle position, written so it can't overflow.
- `int v = matrix[mid / n][mid % n];`: turn the flat position into (row, column) and read that cell.
- `if (v == target) return true;`: found it.
- `if (v < target) lo = mid + 1;`: the middle is too small, so everything up to `mid` is too small too. Search to the right of `mid`.
- `else hi = mid - 1;`: the middle is too big, so search to the left of `mid`.
- `}`: end of the loop.
- `return false;`: the range is empty and we never found `target`.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (example grid, `n = 4`, `target = 3`)
Flat list: `[1, 3, 5, 7, 10, 11, 16, 20, 23, 30, 34, 60]` (positions 0–11).

| lo | hi | mid | row = mid/4 | col = mid%4 | v | Action |
|---|---|---|---|---|---|---|
| 0 | 11 | 5 | 1 | 1 | 11 | 11 > 3, hi = 4 |
| 0 | 4 | 2 | 0 | 2 | 5 | 5 > 3, hi = 1 |
| 0 | 1 | 0 | 0 | 0 | 1 | 1 < 3, lo = 1 |
| 1 | 1 | 1 | 0 | 1 | 3 | found, return true |

With `target = 13`: mid 5 (11 < 13) → lo 6; mid 8 (23 > 13) → hi 7; mid 6 (16 > 13) → hi 5; now lo 6 > hi 5, return `false`.

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force | O(m × n) | O(1) | checks every cell |
| Row search, then column search | O(log m + log n) | O(1) | two binary searches |
| Optimized (one flat binary search) | O(log(m × n)) | O(1) | halves the range each step |

Note that O(log m + log n) and O(log(m × n)) are the same thing, because log(m × n) = log m + log n. We pick the single search for shorter, safer code. No memory trade-off: all versions use O(1) extra space.

## 10. Tricky parts
- **Divide by `n` (columns), not `m` (rows):** the row of position `mid` is `mid / n` because each row holds `n` numbers.
- **`hi = m * n - 1`, not `m * n`:** positions start at 0, so the last valid one is `m*n - 1`.
- **This trick needs the second rule** (each row starts above the previous row's end). Problem 240. Search a 2D Matrix II drops that rule, and then the grid is *not* one sorted list, so you need a different method (start at the top-right corner and walk).

## 11. Common mistakes
- Using `mid / m` and `mid % m`, which mixes up rows and columns whenever the grid isn't square.
- Writing `while (lo < hi)` with `hi = mid - 1`, which can skip the last remaining cell.
- Copying the grid (forgetting the `&`), which costs O(m × n) time and memory before the search even starts.
- Building a flat `vector` first. It's correct, but it spends O(m × n) time and memory, which throws away the whole point of binary search.

## 12. Pattern
**Binary search on a sorted space, with an index mapping.** The data doesn't have to be a plain array; it just has to be sorted when you read it in some fixed order.

Other problems that use it:
- 704. Binary Search (Day 3)
- 35. Search Insert Position (Day 4)
- 240. Search a 2D Matrix II (different trick, same family)
- 33. Search in Rotated Sorted Array
- 378. Kth Smallest Element in a Sorted Matrix

## 13. Memory trick
**"Rows glued in a line: row is divide, column is remainder."**

Picture cutting the grid's rows apart with scissors and taping them end to end into one long paper strip. The numbers on the strip go up from left to right. You do a normal binary search on the strip. When you need to find a strip position on the real grid, divide by the row length to get the row, and the remainder is the column.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Rows are sorted and each row starts bigger than the previous row ends. I return whether `target` is present. The grid is at least 1 × 1, right?"
2. **Brute force:** "Scanning every cell is O(m × n) and ignores the sorting."
3. **Spot the waste:** "Because of the two rules, reading row by row gives one fully sorted list. So this is really a 1D binary search in disguise."
4. **The improvement:** "I binary search positions 0 to m·n − 1 and map each position to `matrix[mid / n][mid % n]`. That's O(log(m·n)) time and O(1) space, with no copying."
5. **Edge cases:** "One cell: lo = hi = 0, one check. Target smaller than everything: hi keeps dropping until it's below lo. Target larger than everything: lo moves past the end. Non-square grid: dividing by `n` (columns) keeps the mapping right."
6. **What interviewers look for:** that you notice the "one long sorted list" view quickly; that your mapping uses columns; that you write the binary search without off-by-one bugs; and that you know the follow-up. A strong extra line: "If the second rule were missing, like in problem 240, I'd start from the top-right corner: move left if the number is too big, down if it's too small, which is O(m + n)."
