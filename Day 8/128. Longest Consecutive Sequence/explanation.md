# 128. Longest Consecutive Sequence (Medium)

## 1. Problem in simple words
You get a list of whole numbers in any order, maybe with repeats. Find the longest run of numbers that follow one another with no gap, like `4, 5, 6, 7`. The run doesn't need to be next to each other in the list, it only needs the values. Return the length of the longest run. The list has 0 to 100,000 numbers, each between -10⁹ and 10⁹. The problem asks for an O(n) algorithm.

## 2. Example
- `nums = [100, 4, 200, 1, 3, 2]` → `4` (the run is `1, 2, 3, 4`)
- `nums = [0, 3, 7, 2, 5, 8, 4, 6, 0, 1]` → `9` (`0` to `8`)
- `nums = [1, 0, 1, 2]` → `3` (`0, 1, 2`; the repeated 1 doesn't break it)

## 3. Brute force
For each number `x`, check whether `x + 1` is in the list, then `x + 2`, and so on, by searching the whole list each time. Count how far you get.

Steps:
- For each `x` in `nums`:
  - `len = 1`.
  - While `x + len` is somewhere in `nums` (search the list), `len++`.
  - Keep the biggest `len`.

```cpp
int best = 0;
for (int x : nums) {
    int len = 1;
    while (find(nums.begin(), nums.end(), x + len) != nums.end()) len++;
    best = max(best, len);
}
return best;
```
- `int best = 0;`: longest run found so far (0 for an empty list).
- `for (int x : nums) {`: try each number as the start of a run.
- `int len = 1;`: the run has at least `x` itself.
- `while (find(nums.begin(), nums.end(), x + len) != nums.end()) len++;`: search the whole list for the next value; if found, the run grows. `find` returns `nums.end()` when the value isn't there.
- `best = max(best, len);`: keep the longest.
- `}`: end of the loop.
- `return best;`: the answer.

**Why it's slow:** each run step searches the whole list (n steps), a run can be up to n long, and we start from every number. That's O(n³) in the worst case, hopeless for 100,000 numbers. (Also `x + len` can overflow `int` near 10⁹.)

Analogy: you're arranging a shuffled deck of numbered cards. For each card you search the whole messy pile for the next number, then the next, starting over for every card.

## 4. Optimized logic
There are two good ideas. We use the first one because it does better on LeetCode's real tests, and explain the second because it's what the "O(n)" line in the problem asks about.

### Idea A (our code): sort in place, then one walk
After sorting, numbers that follow one another in value sit right next to each other in the array. Then one left-to-right walk finds every run.

Steps:
- If the list is empty, return 0.
- Sort `nums`.
- Walk from the second number. Compare each number with the one before it:
  - Same value (a repeat)? Skip it; the run neither grows nor breaks.
  - Exactly one more? The run grows: `run++`.
  - Anything else? A gap; start a new run: `run = 1`.
  - Keep `best = max(best, run)`.

### Idea B: hash set, only start at the beginning of a run
Put all numbers in an `unordered_set`. For each number `x` that has **no** `x - 1` in the set (so it's the start of a run), count `x + 1, x + 2, …` with fast set lookups. Each number is counted in exactly one run, so it's O(n) on average.

### Why we picked A (the trade-off)
- **Runtime:** B is O(n) on paper, A is O(n log n). But B does about 2–3 hash operations per number, each one jumping around memory, plus building the set allocates up to 100,000 nodes on the heap. Sorting a plain array is very cache-friendly. On LeetCode's tests (n ≤ 100,000), the sort version usually runs faster.
- **Memory:** A sorts in place, so the extra memory is just the sort's small stack, O(log n). B stores every number again in a hash set, O(n), and hash nodes cost several times more than the numbers themselves. A wins clearly on the memory chart.
- **When B is better:** in an interview that insists on strict O(n), or when you must not change the input. Say so out loud.

Analogy for A: tip the shuffled cards out and sort them into a line on the table. Now you just walk along the line and see where the numbers stop following one another.

## 5. Key concepts
- **Sorting puts value-neighbours side by side:** after sorting, `x` and `x + 1` (if present) are adjacent. Why it helps: one walk replaces all the searching. Analogy: lining up students by height makes it easy to spot the gaps.
- **Handling duplicates by skipping:** in `[0, 1, 1, 2]` the second 1 must not reset or grow the run. `continue` skips it. Analogy: two copies of the same page in a book don't add a page and don't break the story.
- **In-place sort (`sort(nums.begin(), nums.end())`):** sorts the vector itself without making a copy. It's introsort, O(n log n) time and O(log n) extra stack.
- **Hash set "start of a run" trick (Idea B):** only begin counting at numbers with no left neighbour, so each run is counted once. Analogy: only the first person in a queue starts counting the queue.
- **`continue`:** jumps straight to the next loop step, skipping the rest of this one.
- **The `(int)` cast in the loop condition:** `nums.size()` is unsigned; comparing it with an `int i` can trigger a warning. `(int)` makes both the same type.
- **Overflow care:** we compare `nums[i] == nums[i - 1] + 1`. The biggest value is 10⁹ and `10⁹ + 1` still fits in an `int`, so this is safe.

## 6. Code
```cpp
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        if (nums.empty()) return 0;          // no numbers, no streak
        sort(nums.begin(), nums.end());      // in place: neighbours in value become neighbours in the array
        int best = 1, run = 1;
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] == nums[i - 1]) continue;              // duplicate: streak neither grows nor breaks
            if (nums[i] == nums[i - 1] + 1) run++;              // next number in the chain
            else run = 1;                                       // gap: start a new streak
            best = max(best, run);
        }
        return best;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable from outside.
- `int longestConsecutive(vector<int>& nums) {`: takes the list by reference (`&`) so we can sort LeetCode's own copy without copying it; returns the longest run's length.
- `if (nums.empty()) return 0;          // no numbers, no streak`: an empty list has no run. This also keeps `best = 1` below from being wrong.
- `sort(nums.begin(), nums.end());      // in place: neighbours in value become neighbours in the array`: sorts the numbers from smallest to biggest, right inside the vector.
- `int best = 1, run = 1;`: there's at least one number, so the shortest possible run is 1. `run` is the current run's length, `best` the longest so far.
- `for (int i = 1; i < (int)nums.size(); i++) {`: walk from the second number to the end, always comparing with the one before.
- `if (nums[i] == nums[i - 1]) continue;              // duplicate: streak neither grows nor breaks`: same value as before, so skip it.
- `if (nums[i] == nums[i - 1] + 1) run++;              // next number in the chain`: exactly one bigger, so the run grows.
- `else run = 1;                                       // gap: start a new streak`: bigger by more than one, so a new run starts with this number.
- `best = max(best, run);`: remember the longest run seen so far.
- `}`: end of the loop.
- `return best;`: the answer.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`nums = [100, 4, 200, 1, 3, 2]`)
After sorting: `[1, 2, 3, 4, 100, 200]`. Start `best = 1, run = 1`.

| i | nums[i-1] | nums[i] | What happens | run | best |
|---|---|---|---|---|---|
| 1 | 1 | 2 | +1, grows | 2 | 2 |
| 2 | 2 | 3 | +1, grows | 3 | 3 |
| 3 | 3 | 4 | +1, grows | 4 | 4 |
| 4 | 4 | 100 | gap, restart | 1 | 4 |
| 5 | 100 | 200 | gap, restart | 1 | 4 |

Answer: `4`.

Duplicate check with `[1, 0, 1, 2]`: sorted `[0, 1, 1, 2]`. `i=1`: 0→1 grows, run 2. `i=2`: 1→1 duplicate, skipped, run stays 2. `i=3`: 1→2 grows, run 3. Answer `3`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (search for each next value) | O(n³) | O(1) | for each start, each step searches the list |
| Hash set, start-of-run trick | O(n) average | O(n) | each number looked up a few times; set stores all numbers |
| Sort in place + walk (ours) | O(n log n) | O(log n) | sort dominates; walk is O(n) |

Trade-off: the hash set wins on paper (O(n) vs O(n log n)) but uses O(n) memory and slow, scattered hash lookups. For n ≤ 100,000, sorting is usually faster in practice and far lighter on memory, so it scores better on both LeetCode charts. If an interviewer demands O(n), switch to the hash set and say why.

## 10. Tricky parts
- **Duplicates:** they must be skipped, not treated as a break. `[1, 1, 2]` has a run of 2.
- **Empty list:** return 0, not 1.
- **Negative numbers:** they work the same; sorting handles them.
- **The answer doesn't have to touch the first or last number**, so update `best` inside the loop, not only at the end.
- **Changing the input:** sorting reorders `nums`. LeetCode allows it, but mention it in an interview.

## 11. Common mistakes
- Resetting `run = 1` on a duplicate, which splits runs like `0, 1, 1, 2` in two.
- Starting `best` at 0 and forgetting a single-element list should return 1 (our `best = 1` after the empty check handles it).
- In the hash-set version, counting from every number instead of only run starts, which turns O(n) into O(n²).
- In the hash-set version, using `x + 1` with `x = INT_MAX`-style values without thinking about overflow.

## 12. Pattern
**Sort, then scan neighbours** (and the hash-set alternative: **"only start at the beginning"**). Same "sort first so the answer is about neighbours" idea as Day 6's 56. Merge Intervals and Day 7's 15. 3Sum.

Other problems that use it:
- 56. Merge Intervals (sort, then merge neighbours)
- 217. Contains Duplicate (sort, then compare neighbours)
- 228. Summary Ranges (runs in a sorted list)
- 674. Longest Continuous Increasing Subsequence (one walk with a run counter)
- 1. Two Sum / 349. Intersection of Two Arrays (hash set membership)

## 13. Memory trick
**"Line them up, then count the steps without gaps."**

Picture a shuffled pile of numbered tiles. You lay them in order on the floor, then walk along them: every time the next tile is exactly one higher you take another step on the same path; a repeated tile is just a second tile under your foot; a jump means you start a new path. The longest path you walked is the answer.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Longest run of consecutive values, order in the list doesn't matter, duplicates allowed. Can I modify the input? Is the list possibly empty?"
2. **Brute force first:** "For each number, repeatedly search for the next value. Up to O(n³)."
3. **Spot the waste:** "All the time goes into searching. Either sort so neighbours are adjacent, or use a hash set for O(1) lookups."
4. **The improvement:** give both. "Sort in place and walk once: O(n log n) time, O(log n) space. Or a hash set and only count from numbers with no x - 1: O(n) average time, O(n) space."
5. **Pick one with a reason:** "The problem says O(n), so in an interview I'd write the hash-set version. In practice for 10⁵ numbers, sorting is often faster and uses much less memory." This trade-off is exactly what good interviewers want to hear.
6. **Edge cases:** empty list, all the same number, negative numbers, two runs of equal length.
7. **What interviewers look for:** the "start only at the beginning of a run" insight in the hash version (that's what makes it O(n)), correct handling of duplicates, and an honest comparison of theory vs real speed.
