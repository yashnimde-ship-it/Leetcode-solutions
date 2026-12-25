# 56. Merge Intervals (Medium)

## 1. Problem in simple words
You get a list of intervals, each written as `[start, end]`, like time slots on a calendar. Some of them overlap. Merge every group of overlapping intervals into one, and return the list of intervals that no longer overlap. Intervals that only **touch** (like `[1, 4]` and `[4, 5]`) also count as overlapping.

## 2. Example
- `[[1, 3], [2, 6], [8, 10], [15, 18]]` → `[[1, 6], [8, 10], [15, 18]]` (`[1, 3]` and `[2, 6]` overlap).
- `[[1, 4], [4, 5]]` → `[[1, 5]]` (they touch at 4).
- `[[4, 7], [1, 4]]` → `[[1, 7]]` (the input isn't sorted).

## 3. Brute force
Keep merging any two overlapping intervals until no two overlap.

Steps:
- Repeat:
  - Look at every pair `(i, j)`. If they overlap, replace `i` with their union, delete `j`, and start the search again.
- Stop when a full pass finds no overlapping pair.

```cpp
bool changed = true;
while (changed) {
    changed = false;
    for (int i = 0; i < (int)intervals.size() && !changed; i++)
        for (int j = i + 1; j < (int)intervals.size() && !changed; j++)
            if (intervals[i][0] <= intervals[j][1] && intervals[j][0] <= intervals[i][1]) {
                intervals[i] = {min(intervals[i][0], intervals[j][0]), max(intervals[i][1], intervals[j][1])};
                intervals.erase(intervals.begin() + j);
                changed = true;
            }
}
return intervals;
```
- `bool changed = true;`: a flag that says "we merged something, so look again".
- `while (changed) {`: keep repeating while merges still happen.
- `changed = false;`: assume this pass will find nothing.
- `for (int i = 0; i < (int)intervals.size() && !changed; i++)`: pick the first interval of a pair; stop early once a merge happened.
- `for (int j = i + 1; j < (int)intervals.size() && !changed; j++)`: pick the second interval of the pair.
- `if (intervals[i][0] <= intervals[j][1] && intervals[j][0] <= intervals[i][1]) {`: two intervals overlap when each one starts before (or when) the other ends.
- `intervals[i] = {min(intervals[i][0], intervals[j][0]), max(intervals[i][1], intervals[j][1])};`: replace `i` with the union: the earliest start and the latest end.
- `intervals.erase(intervals.begin() + j);`: remove `j`, since it's now part of `i`.
- `changed = true;`: we merged, so start over.
- `}`: end of the if.
- `}`: end of the while.
- `return intervals;`: nothing overlaps any more.

**Why it's slow:** each pass checks up to n² pairs, and there can be up to n merges, so it can reach O(n³). With 10,000 intervals (the limit), that's far too slow. Each `erase` also shifts the rest of the list.

Analogy: a stack of meeting slips in random order. You compare every slip with every other slip, staple two together if they overlap, and then start comparing all over again from the top.

## 4. Optimized logic
**Sort the intervals by start time.** After sorting, any interval that overlaps the current merged block must come right after it. So one left-to-right pass is enough: keep a "current block"; for each next interval, either stretch the block (if it overlaps) or close the block and start a new one.

Steps:
- Sort `intervals` by start.
- `w` = index of the current merged block, starting at 0 (the first interval).
- For each `i` from 1 to the end:
  - If `intervals[i]` starts at or before the block's end (`intervals[i][0] <= intervals[w][1]`), it overlaps: stretch the block's end to `max(block end, intervals[i][1])`.
  - Otherwise there's a gap: move `w` one step and put `intervals[i]` there as the new block.
- Cut the list to the first `w + 1` blocks and return it.

Why this helps:
- **Runtime:** sorting is O(n log n), then one pass is O(n). Total O(n log n). For 10,000 intervals, that's about 140,000 steps instead of billions.
- **Memory:** we reuse the input list as the answer. The merged blocks are written into the front of `intervals` itself, so we don't build a second list of small vectors. That's what keeps memory low on LeetCode's chart.
- **`swap` instead of copying:** moving a new block forward with `swap(intervals[++w], intervals[i])` only trades the two inner vectors' pointers. No numbers are copied and no memory is allocated.
- **Sorting by start only:** the lambda `a[0] < b[0]` compares one number. The default vector comparison compares element by element, which does a little more work. The end order doesn't matter, because we take `max` of the ends anyway.
- **`return move(intervals)`:** hands the list back without copying it. Without `move`, returning a reference parameter would copy the whole list.

Analogy: lay all meeting slips on the table in order of start time. Walk along them with a highlighter. As long as the next meeting starts before the current highlighted stretch ends, extend the highlight. When there's a gap, lift the pen and start a new highlight.

## 5. Key concepts
- **Sorting to bring related items together:** after sorting by start, overlapping intervals sit next to each other. Analogy: sorting your bills by date puts all of one week's bills together.
- **Overlap test for sorted intervals:** if `next.start <= current.end`, they overlap (touching counts). Because of the sort, `next.start >= current.start` is already true, so one check is enough.
- **Extending with `max`:** a later interval may be completely inside the current block (`[1, 10]` then `[2, 3]`). Taking `max(end1, end2)` keeps the block's end correct. Analogy: a longer meeting already covers a shorter one inside it.
- **In-place writing with a write pointer `w`:** like Day 5's 26. Remove Duplicates, `w` marks the last finished block at the front; `i` reads ahead. `w` is never ahead of `i`, so nothing unread is overwritten.
- **Lambda comparator:** `[](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; }` is a tiny unnamed function that tells `sort` "put `a` before `b` if it starts earlier". The `const &` avoids copying vectors during comparisons.
- **`swap`, `resize` and `move`:** `swap` exchanges two vectors cheaply; `resize(w + 1)` cuts off the leftovers at the end; `move` gives the list away without a copy.

## 6. Code
```cpp
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; });  // by start
        int w = 0;                                            // last merged interval
        for (int i = 1; i < (int)intervals.size(); i++) {
            if (intervals[i][0] <= intervals[w][1])           // overlaps: stretch the end
                intervals[w][1] = max(intervals[w][1], intervals[i][1]);
            else
                swap(intervals[++w], intervals[i]);           // gap: start a new merged interval
        }
        intervals.resize(w + 1);                              // drop the leftovers
        return move(intervals);                               // hand back without copying
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call the function.
- `vector<vector<int>> merge(vector<vector<int>>& intervals) {`: returns a list of intervals. The input is passed by reference (`&`), so we can sort and reuse it without a copy.
- `sort(intervals.begin(), intervals.end(),`: sort the whole list, using the rule on the next line.
- `[](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; });  // by start`: the rule: `a` goes first if its start `a[0]` is smaller. `const &` means we look at the intervals without copying them.
- `int w = 0;                                            // last merged interval`: the current merged block is at index 0, the first interval after sorting. (The problem promises at least one interval.)
- `for (int i = 1; i < (int)intervals.size(); i++) {`: read every other interval in order. `(int)` turns the unsigned size into an int.
- `if (intervals[i][0] <= intervals[w][1])           // overlaps: stretch the end`: the next interval starts before or exactly when the current block ends.
- `intervals[w][1] = max(intervals[w][1], intervals[i][1]);`: stretch the block's end to whichever end is later.
- `else`: otherwise there's a gap between the block and this interval.
- `swap(intervals[++w], intervals[i]);           // gap: start a new merged interval`: `++w` moves `w` forward first, then we swap this interval into that slot. Now it is the current block. (When `w == i`, it swaps with itself, which is harmless.)
- `}`: end of the loop.
- `intervals.resize(w + 1);                              // drop the leftovers`: the first `w + 1` slots hold the merged blocks; cut away everything after.
- `return move(intervals);                               // hand back without copying`: give the list to LeetCode by moving it, not copying it.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`[[1, 3], [2, 6], [8, 10], [15, 18]]`)
Already sorted by start. `w = 0`, block `[1, 3]`.

| i | intervals[i] | Block intervals[w] | Overlap? | Action | Front of list after |
|---|---|---|---|---|---|
| 1 | [2, 6] | [1, 3] | 2 ≤ 3, yes | end = max(3, 6) = 6 | [1, 6] |
| 2 | [8, 10] | [1, 6] | 8 ≤ 6? no | w = 1, swap in [8, 10] | [1, 6], [8, 10] |
| 3 | [15, 18] | [8, 10] | 15 ≤ 10? no | w = 2, swap in [15, 18] | [1, 6], [8, 10], [15, 18] |

`resize(3)`, return `[[1, 6], [8, 10], [15, 18]]`.

For `[[4, 7], [1, 4]]`: sorting gives `[[1, 4], [4, 7]]`. `4 ≤ 4`, so the block becomes `[1, 7]`. Return `[[1, 7]]`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (merge any pair, repeat) | up to O(n³) | O(1) | n² pair checks per pass, up to n passes, plus erase shifts |
| Optimized (sort + one pass) | O(n log n) | O(log n) | the sort dominates; `std::sort` uses a little stack; the answer reuses the input |

The trade-off: we change the input list (sort it and reuse it). LeetCode allows that, and it saves building a whole second list. If you were not allowed to change the input, you'd copy it first, costing O(n) extra memory.

## 10. Tricky parts
- **Touching counts as overlapping:** use `<=`, not `<`, so `[1, 4]` and `[4, 5]` merge.
- **Use `max` for the end:** a short interval inside a long one must not shrink the block.
- **Sort first:** without sorting, `[[4, 7], [1, 4]]` would not merge in one pass.
- **`++w` before `swap`:** `w` must move to the next free slot first; `w++` would overwrite the current block.

## 11. Common mistakes
- Setting the block's end to `intervals[i][1]` instead of the `max`, which breaks on `[[1, 10], [2, 3]]`.
- Using `<` in the overlap check and leaving touching intervals separate.
- Forgetting to add the last block when building a new answer list (the in-place version avoids this, because the last block is already in place).
- Sorting with a comparator that takes vectors by value (`vector<int> a`), which copies two vectors on every comparison and is much slower.

## 12. Pattern
**Sort, then sweep (interval merging).** Sort by start so overlaps become neighbours, then make one pass with a "current block". The write-pointer part is the same idea as Day 5's 26. Remove Duplicates from Sorted Array.

Other problems that use it:
- 57. Insert Interval
- 252. Meeting Rooms (do any intervals overlap?)
- 435. Non-overlapping Intervals
- 452. Minimum Number of Arrows to Burst Balloons
- 986. Interval List Intersections

## 13. Memory trick
**"Sort by start, then stretch or start."**

Picture a highlighter moving along a timeline of meetings sorted by start time. If the next meeting begins before your highlight ends, you **stretch** the highlight. If there's a gap, you lift the pen and **start** a new highlight. At the end, each highlight is one merged interval.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Merge all overlapping intervals and return the rest. Do touching intervals like [1,4] and [4,5] count as overlapping? Is the input sorted? Can I change the input?" (Touching counts; not sorted; changing it is fine.)
2. **Brute force:** "Keep merging any overlapping pair until none is left. That's O(n²) per pass and up to O(n³) total."
3. **Spot the waste:** "I compare far-apart intervals that can't overlap. If I sort by start, every overlap is with the block right before."
4. **The improvement:** "Sort by start, then one pass: if the next start is at most the current end, stretch the end with max; else start a new block. O(n log n) time. I reuse the input as the output to save memory."
5. **Edge cases:** "One interval. All overlapping into one. None overlapping. One interval completely inside another (that's why I use max). Touching ends (that's why I use <=)."
6. **What interviewers look for:** that you **sort first** and can explain why it makes one pass enough; that you handle the "inside" case with `max`; and that you mention the trade-off of changing the input. A strong follow-up: "For 57. Insert Interval, the list is already sorted, so I can do it in O(n) without sorting."
