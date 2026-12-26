# 15. 3Sum (Medium)

## 1. Problem in simple words
You get a list of whole numbers. Find **all different groups of three numbers** (from three different positions) that add up to **0**. Each group should appear only once: `[-1, 0, 1]` and `[0, -1, 1]` count as the same group. The order of groups and of numbers inside a group doesn't matter. The list can have up to 3,000 numbers.

## 2. Example
- `nums = [-1, 0, 1, 2, -1, -4]` → `[[-1, -1, 2], [-1, 0, 1]]`
- `nums = [0, 1, 1]` → `[]` (no group sums to 0)
- `nums = [0, 0, 0]` → `[[0, 0, 0]]`

## 3. Brute force
Try every possible group of three positions, check the sum, and use a set to throw away repeated groups.

Steps:
- Three nested loops pick positions `i < j < k`.
- If the three numbers add to 0, sort the three and put them in a set (so repeats are dropped).
- Copy the set into the answer.

```cpp
set<vector<int>> seen;
int n = nums.size();
for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
        for (int k = j + 1; k < n; k++)
            if (nums[i] + nums[j] + nums[k] == 0) {
                vector<int> t = {nums[i], nums[j], nums[k]};
                sort(t.begin(), t.end());
                seen.insert(t);
            }
return vector<vector<int>>(seen.begin(), seen.end());
```
- `set<vector<int>> seen;`: a set keeps only one copy of each group.
- `int n = nums.size();`: how many numbers there are.
- `for (int i = 0; i < n; i++)`: first position.
- `for (int j = i + 1; j < n; j++)`: second position, always after the first.
- `for (int k = j + 1; k < n; k++)`: third position, always after the second, so no position is used twice.
- `if (nums[i] + nums[j] + nums[k] == 0) {`: found a group that sums to 0.
- `vector<int> t = {nums[i], nums[j], nums[k]};`: put the three numbers in a small list.
- `sort(t.begin(), t.end());`: sort it so `[0, -1, 1]` and `[-1, 0, 1]` look identical.
- `seen.insert(t);`: add it; the set ignores it if it's already there.
- `}`: end of the `if`.
- `return vector<vector<int>>(seen.begin(), seen.end());`: copy every group from the set into the answer list.

**Why it's slow:** three nested loops is O(n³). With `n = 3,000` that's about 4.5 billion checks: Time Limit Exceeded. The set also costs extra memory and time.

Analogy: to find three friends whose pocket money adds to exactly zero debt, you try every possible trio in a 3,000-student school one by one.

## 4. Optimized logic
**Sort first**, then fix one number and use **two pointers** for the other two.

After sorting, if we fix `nums[i]`, we need two numbers after it that add to `-nums[i]`. In a sorted range that's exactly Day 2's 167. Two Sum II: one pointer `lo` at the left, one pointer `hi` at the right.
- Sum too small? Move `lo` right (bigger number).
- Sum too big? Move `hi` left (smaller number).
- Sum is 0? Save it, then skip repeats.

Steps:
- Sort `nums` in place.
- For each `i` from 0 to `n - 3`:
  - If `nums[i] > 0`, stop: all later numbers are positive too, so no sum can be 0.
  - If `nums[i]` equals `nums[i - 1]`, skip it: we'd find the same groups again.
  - If `nums[i] + nums[i+1] + nums[i+2] > 0`, stop: even the smallest group from here is too big.
  - If `nums[i] + nums[n-2] + nums[n-1] < 0`, skip this `i`: even the biggest group with it is too small.
  - Run two pointers `lo = i + 1`, `hi = n - 1` as above. After saving a group, move `lo` past equal numbers and `hi` past equal numbers, then step both once more.

Why this helps:
- **Runtime:** sorting is O(n log n). For each `i`, the two pointers together walk at most `n` steps, so O(n²) total. With `n = 3,000` that's about 4.5 million steps instead of 4.5 billion.
- **No set needed:** skipping equal neighbours removes duplicates for free, saving time and memory.
- **The four early checks** cut whole rounds of work, which helps LeetCode's runtime chart.
- **Memory:** sorting the input **in place** instead of copying it or using a hash set means only O(log n) extra for the sort itself, plus the answer.

Analogy: line all students up by pocket money, from most debt to most savings. Pick one student, then put one finger on the poorest student after them and one on the richest. If the total is too negative, move the left finger right; too positive, move the right finger left. Each finger only ever moves inward.

## 5. Key concepts
- **Sorting to unlock two pointers:** once sorted, moving left gives smaller numbers and moving right gives bigger ones, so we always know which pointer to move. Analogy: in a height-ordered line, you know that the next person to the right is taller.
- **Reduce 3Sum to 2Sum:** fixing one number turns "find three" into "find two that add to a target". Why it helps: 2Sum on sorted data is O(n), so the whole thing is O(n²). Analogy: planning a trip with three stops: pick the first city, then only plan the other two.
- **Skipping duplicates by comparing neighbours:** after sorting, equal numbers sit side by side. Skip a number equal to the one before it, and you never build the same group twice. Analogy: in a sorted stack of identical ₹10 notes, you only need to look at the first one.
- **Pruning (early exit):** checks like "smallest possible sum is already > 0" let us stop early. Analogy: if the cheapest three items in the shop already cost more than your budget, stop shopping.
- **`push_back({a, b, c})`:** builds a 3-element vector right inside the answer list.
- **Pass by reference (`vector<int>&`)** lets us sort LeetCode's list itself instead of a copy. That's allowed here, because the problem doesn't need the original order.

## 6. Code
```cpp
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());                         // sort in place: enables two pointers and duplicate skipping
        int n = nums.size();
        vector<vector<int>> ans;
        for (int i = 0; i < n - 2; i++) {
            if (nums[i] > 0) break;                             // smallest number positive: no sum can be 0
            if (i > 0 && nums[i] == nums[i - 1]) continue;      // same first number as before: same triplets
            if (nums[i] + nums[i + 1] + nums[i + 2] > 0) break; // even the smallest triplet is too big
            if (nums[i] + nums[n - 2] + nums[n - 1] < 0) continue; // even the biggest triplet is too small
            int lo = i + 1, hi = n - 1;
            while (lo < hi) {
                int sum = nums[i] + nums[lo] + nums[hi];
                if (sum < 0) lo++;                              // need bigger: move left pointer right
                else if (sum > 0) hi--;                         // need smaller: move right pointer left
                else {
                    ans.push_back({nums[i], nums[lo], nums[hi]});
                    while (lo < hi && nums[lo] == nums[lo + 1]) lo++; // skip repeats of the middle number
                    while (lo < hi && nums[hi] == nums[hi - 1]) hi--; // skip repeats of the last number
                    lo++;
                    hi--;
                }
            }
        }
        return ans;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable from outside the class.
- `vector<vector<int>> threeSum(vector<int>& nums) {`: returns a list of groups, where each group is a `vector<int>`. The `&` gives us LeetCode's real list, so sorting it costs no copy.
- `sort(nums.begin(), nums.end());`: sorts the numbers from small to big, in place.
- `int n = nums.size();`: stores the length as a signed `int`. This matters: `nums.size() - 2` on an unsigned type would wrap to a huge number if the list were short; `n - 2` with `int` is safe.
- `vector<vector<int>> ans;`: the answer list, empty at first. No `reserve`, because we can't know how many groups there will be.
- `for (int i = 0; i < n - 2; i++) {`: `i` is the first number of the group; we stop at `n - 3` so there's room for two more numbers after it.
- `if (nums[i] > 0) break;`: the smallest number of the group is positive, so all three are positive and can't sum to 0. Stop the whole loop.
- `if (i > 0 && nums[i] == nums[i - 1]) continue;`: same first number as the last round, so all its groups were already found. `continue` jumps to the next `i`. The `i > 0 &&` check stops us from reading `nums[-1]`.
- `if (nums[i] + nums[i + 1] + nums[i + 2] > 0) break;`: the three smallest choices from here already add to more than 0; any later `i` is even bigger. Stop.
- `if (nums[i] + nums[n - 2] + nums[n - 1] < 0) continue;`: with this `nums[i]`, even the two biggest numbers can't reach 0. Try the next `i`.
- `int lo = i + 1, hi = n - 1;`: left pointer just after `i`, right pointer at the end.
- `while (lo < hi) {`: keep going while the two pointers haven't met.
- `int sum = nums[i] + nums[lo] + nums[hi];`: the current group's total. Values are at most 10⁵ in size, so the sum fits in an `int`.
- `if (sum < 0) lo++;`: too small, so take a bigger middle number.
- `else if (sum > 0) hi--;`: too big, so take a smaller last number.
- `else {`: the sum is exactly 0.
- `ans.push_back({nums[i], nums[lo], nums[hi]});`: save this group.
- `while (lo < hi && nums[lo] == nums[lo + 1]) lo++;`: move `lo` to the last copy of its number, so the next step lands on a new value.
- `while (lo < hi && nums[hi] == nums[hi - 1]) hi--;`: the same for `hi`, moving left.
- `lo++;`: step onto a new middle number.
- `hi--;`: step onto a new last number. Moving only one wouldn't help: with `nums[i]` fixed, changing one number alone can't keep the sum at 0.
- `}`: end of the `else`.
- `}`: end of the `while` loop.
- `}`: end of the `for` loop.
- `return ans;`: all groups found.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`nums = [-1, 0, 1, 2, -1, -4]`)
After sorting: `[-4, -1, -1, 0, 1, 2]` (positions 0 to 5), `n = 6`.

**i = 0, nums[i] = -4.** Smallest triplet `-4 + -1 + -1 = -6`, not > 0. Biggest `-4 + 1 + 2 = -1 < 0`, so skip this `i`.

**i = 1, nums[i] = -1.** Checks pass (smallest `-1 + -1 + 0 = -2`, biggest `-1 + 1 + 2 = 2`).

| lo | hi | nums[lo] | nums[hi] | sum | Action |
|---|---|---|---|---|---|
| 2 | 5 | -1 | 2 | 0 | save [-1, -1, 2]; no repeats; lo = 3, hi = 4 |
| 3 | 4 | 0 | 1 | 0 | save [-1, 0, 1]; lo = 4, hi = 3 |

`lo` is not `< hi`, so this round ends.

**i = 2, nums[i] = -1.** Same as `nums[1]`, so skip (no duplicate groups).

**i = 3, nums[i] = 0.** Smallest triplet `0 + 1 + 2 = 3 > 0`, so break.

Answer: `[[-1, -1, 2], [-1, 0, 1]]`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (3 loops + set) | O(n³ log k) | O(k) | every trio; k = number of distinct groups in the set |
| Hash set per i | O(n²) | O(n) | works, but hashing is slower and uses memory |
| Optimized (sort + two pointers) | O(n²) | O(log n) | sort, then a linear two-pointer scan per i (the answer list isn't counted) |

Trade-off: sorting changes the order of the input array. That's fine here because the problem only wants the groups, and it saves the memory a copy or a hash set would use.

## 10. Tricky parts
- **Skipping duplicates in three places:** for `i`, for `lo`, and for `hi`. Missing any one gives repeated groups.
- **Skip `i` duplicates by looking back (`nums[i] == nums[i - 1]`), not forward.** Looking forward would wrongly skip `[-1, -1, 2]`, which needs both `-1`s.
- **After a match, move both pointers.** Moving only one can never give another 0 with the same other number.
- **`break` vs `continue`:** "too big" means every later `i` is too big too, so `break`. "Too small" only rules out this `i`, so `continue`.

## 11. Common mistakes
- Forgetting to sort, so two pointers don't work.
- Using a `set` to remove duplicates: correct but slower and heavier.
- Skipping duplicate `i` with `nums[i] == nums[i + 1]` and losing groups like `[-1, -1, 2]`.
- Writing `for (int i = 0; i < nums.size() - 2; i++)` with an unsigned size: if the list had fewer than 2 numbers, `size() - 2` would wrap to a huge number.
- Moving only `lo` after a match and getting stuck or creating duplicates.

## 12. Pattern
**Sort + fix one + two pointers (k-Sum reduction).** It builds on Day 2's 167. Two Sum II and Day 4's 11. Container With Most Water.

Other problems that use it:
- 167. Two Sum II - Input Array Is Sorted
- 16. 3Sum Closest
- 18. 4Sum (fix two, then two pointers)
- 259. 3Sum Smaller
- 611. Valid Triangle Number

## 13. Memory trick
**"Sort, pin one, squeeze two."**

Picture a sorted row of people holding number cards. You pin a badge on one person. Then two friends stand at the two ends of the row after them and walk towards each other: the left friend steps right when the total is too low, the right friend steps left when it's too high. Whenever the total hits zero, you take a photo, and everyone with the same card as the ones in the photo steps aside.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need all unique triplets with sum 0, using three different positions. Order inside a triplet doesn't matter. Can I modify the input?" (Yes.) "Up to 3,000 numbers, so O(n²) is fine but O(n³) isn't."
2. **Brute force:** "Three loops plus a set of sorted triplets: O(n³), too slow."
3. **Spot the waste:** "For a fixed first number, I'm just doing Two Sum on the rest. On a sorted array that's a linear two-pointer scan."
4. **The improvement:** "Sort once, O(n log n). For each `i`, two pointers over the rest, O(n). Total O(n²) time and O(log n) extra space. Duplicates are skipped by comparing neighbours, so no set is needed."
5. **Edge cases:** "All zeros gives one triplet `[0,0,0]`; all positives or all negatives give nothing; many repeated values test the duplicate skipping."
6. **What interviewers look for:** reducing 3Sum to 2Sum, handling duplicates cleanly without a set, correct `break` vs `continue` pruning, and stating the complexity confidently. Expect follow-ups: "3Sum Closest?" (track the closest sum instead), "4Sum?" (one more loop outside), and "Can you do better than O(n²)?" (no simple general method is known; O(n²) is the standard answer).
