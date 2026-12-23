# 11. Container With Most Water (Medium)

## 1. Problem in simple words
You get a list `height`. Each number is a vertical wall standing at that position. Pick **two walls**; together with the ground they make a container. The water it holds is:

`area = (shorter of the two walls) × (distance between them)`

Return the **biggest** area you can get. (You can't tilt the container.)

## 2. Example
- `height = [1, 8, 6, 2, 5, 4, 8, 3, 7]` → `49`. Walls at index 1 (height 8) and index 8 (height 7): the shorter is 7, the distance is 8 − 1 = 7, so 7 × 7 = 49.
- `height = [1, 1]` → `1`. Shorter wall 1, distance 1.

## 3. Brute force
Try every pair of walls and keep the best area.

Steps:
- For every left wall `i`:
  - For every right wall `j` after it:
    - Compute `min(height[i], height[j]) * (j - i)`.
    - Keep the largest.

```cpp
int best = 0;
for (int i = 0; i < (int)height.size(); i++)
    for (int j = i + 1; j < (int)height.size(); j++)
        best = max(best, min(height[i], height[j]) * (j - i));
return best;
```
- `int best = 0;`: the best area seen so far.
- `for (int i = 0; ...)`: choose the left wall.
- `for (int j = i + 1; ...)`: choose a right wall somewhere after it, so every pair is tried once.
- `best = max(best, min(height[i], height[j]) * (j - i));`: the water level is the shorter wall; multiply by the width; keep it if it's bigger.
- `return best;`: the biggest area of all pairs.

**Why it's slow:** with `n` walls there are about n²/2 pairs. `n` can be 100,000, so that's about 5 billion pairs, which is far too slow (Time Limit Exceeded).

Analogy: to find the two people in a stadium who'd make the tallest human ladder, you try every possible pair. That's billions of tries.

## 4. Optimized logic
**Two pointers from both ends: always move the shorter wall inward.**

Steps:
- Start with the widest container: `l = 0` (first wall), `r = n - 1` (last wall).
- While `l < r`:
  - The water level is `h = min(height[l], height[r])`.
  - Compute the area `h * (r - l)` and keep the best.
  - Now move inward. Any wall that is not taller than `h` can never give a bigger area with a smaller width, so skip all of them: move `l` right while `height[l] <= h`, and move `r` left while `height[r] <= h`.
- Return the best.

Why moving the shorter wall is safe: suppose the left wall is shorter. Pair it with *any* wall closer than `r`, and the width gets smaller while the level can't go above the left wall's height. So every other container that uses this left wall is worse. We can throw that wall away for good.

Why this helps:
- **Runtime:** each step moves at least one pointer inward, and they never move back. So at most `n` moves in total: O(n) instead of O(n²).
- **Extra skip loops:** the inner `while` loops jump over walls that can't beat the current level without computing their area. On big inputs this cuts a lot of `min`/`max` work, which helps on LeetCode's runtime chart. It's still O(n) overall.
- **Memory:** a few integers. O(1) extra space; we read `height` by reference without copying it.

Analogy: two people hold a rope between two poles at the far ends of a field. To catch more water, the person at the shorter pole walks inward looking for a taller pole, because the short pole is what's limiting them. Walking from the taller pole would only make things narrower without raising the level.

## 5. Key concepts
- **Area = min height × width:** the shorter wall decides the water level, like the lowest side of a bucket. Analogy: a bucket with one side cut low spills water over that side, no matter how tall the other side is.
- **Two pointers from both ends:** start wide and shrink. Each step throws away one wall that provably can't be part of a better answer. Analogy: squeezing a tube of toothpaste from both ends toward the middle.
- **Greedy elimination:** we make a safe "never again" decision at each step instead of trying everything. The proof (above) is what makes it correct.
- **Skipping walls `<= h`:** any wall not taller than the current level gives smaller width and no higher level, so it can't win. Skipping it avoids useless work.
- **`l < r` inside the skip loops:** keeps the pointers from crossing, so we never read outside the window.

## 6. Code
```cpp
class Solution {
public:
    int maxArea(vector<int>& height) {
        int l = 0, r = (int)height.size() - 1; // widest container first
        int best = 0;
        while (l < r) {
            int h = min(height[l], height[r]); // water level = shorter wall
            best = max(best, h * (r - l));     // area = level * width
            while (l < r && height[l] <= h) l++; // skip walls that can't beat h
            while (l < r && height[r] <= h) r--;
        }
        return best;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call the function.
- `int maxArea(vector<int>& height) {`: takes the wall heights by reference (`&`, so no copy of up to 100,000 numbers) and returns the best area.
- `int l = 0, r = (int)height.size() - 1;`: left pointer at the first wall, right pointer at the last wall. `(int)` turns the unsigned size into a normal integer before subtracting.
- `int best = 0;`: best area found so far.
- `while (l < r) {`: keep going while there are still two different walls.
- `int h = min(height[l], height[r]);`: the water level for this pair is the shorter wall.
- `best = max(best, h * (r - l));`: area = level × width. Keep it if it's the biggest so far. The largest possible value is 10⁴ × 10⁵ = 10⁹, which fits in an `int` (up to about 2.1 × 10⁹).
- `while (l < r && height[l] <= h) l++;`: move the left pointer past every wall that is not taller than `h`. At least one of the two walls equals `h`, so at least one pointer moves, and the loop always makes progress.
- `while (l < r && height[r] <= h) r--;`: same on the right side.
- `}`: end of the outer loop.
- `return best;`: the biggest area.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`height = [1, 8, 6, 2, 5, 4, 8, 3, 7]`)
| Round | l (height) | r (height) | h | width | area | best | Moves |
|---|---|---|---|---|---|---|---|
| 1 | 0 (1) | 8 (7) | 1 | 8 | 8 | 8 | l skips 1 → l=1; r: 7 > 1, stays |
| 2 | 1 (8) | 8 (7) | 7 | 7 | 49 | 49 | l: 8 > 7, stays; r skips 7, 3 → r=6 |
| 3 | 1 (8) | 6 (8) | 8 | 5 | 40 | 49 | l skips 8,6,2,5,4 → l=6 = r, stop |

Answer: `49`. Only 3 areas computed instead of 36 pairs.

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force | O(n²) | O(1) | every pair |
| Two pointers | O(n) | O(1) | each wall is passed at most once |

No time-vs-memory trade-off: both use O(1) space, and two pointers is much faster.

## 10. Tricky parts
- **Proving it's safe to move the shorter wall** is the heart of the problem. Practise saying the argument: "the shorter wall can't do better with any narrower partner."
- **Equal heights:** if both walls are equal, both can move. The skip loops handle that automatically.
- **Overflow:** max area is 10⁹, still inside `int`. If heights were bigger, you'd need `long long`.

## 11. Common mistakes
- Moving the **taller** wall. That can skip the real answer.
- Using `max` of the two heights instead of `min`. Water spills over the shorter wall.
- Using the number of walls between them (`r - l - 1`) as the width. The width is `r - l`.
- Confusing this with 42. Trapping Rain Water, which sums water over all bars. Here it's only two walls.

## 12. Pattern
**Two pointers from both ends with greedy elimination.** Start at the widest/outer choice and discard one side each step when you can prove it can't be in the answer.

Other problems that use it:
- 167. Two Sum II - Input Array Is Sorted (Day 2)
- 125. Valid Palindrome (Day 2)
- 15. 3Sum
- 42. Trapping Rain Water
- 977. Squares of a Sorted Array

## 13. Memory trick
**"The short wall walks."**

Picture two kids holding a tarp between two poles to catch rain. Water always spills over the shorter pole. So the kid at the short pole walks inward hoping to find a taller one. The kid at the tall pole stays put, because walking would only shrink the tarp.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Pick two lines; area is min height times distance; return the max. At least 2 lines, heights can be 0."
2. **Brute force:** "Check all pairs: O(n²). With n up to 10⁵ that's about 5 × 10⁹ pairs, too slow."
3. **Spot the waste:** "Once I've measured a pair, the shorter line can't do better with anyone closer, because width shrinks and its height caps the level. So most pairs never need checking."
4. **The improvement:** "Two pointers at both ends. Measure, then move the shorter side inward. Each line is passed once: O(n) time, O(1) space. I also skip lines no taller than the current level because they can't win."
5. **Edge cases:** "Two lines: one area. All equal heights: the first, widest pair wins. Zeros: area 0, still handled. Max area 10⁹ fits in int."
6. **What interviewers look for:** the **proof** of why moving the shorter pointer never loses the best answer. Many candidates know the trick but can't justify it. Saying the one-line argument clearly is what gets you the strong rating.
