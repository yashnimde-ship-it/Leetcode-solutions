# 217. Contains Duplicate (Easy)

## 1. Problem in simple words
You get a list of numbers called `nums`. Answer one yes/no question: does any number appear **more than once**? Return `true` if some number repeats, and `false` if every number is different.

## 2. Example
- `nums = [1, 2, 3, 1]` → `true`, because 1 shows up twice.
- `nums = [1, 2, 3, 4]` → `false`, because all four numbers are different.
- `nums = [1, 1, 1, 3, 3, 4, 3, 2, 4, 2]` → `true`, because many numbers repeat.

## 3. Brute force
The simplest idea: compare every number with every number after it. If any two are equal, we found a duplicate.

Steps:
- Pick the first number and compare it with every number after it.
- Pick the second number and compare it with every number after it.
- Keep going. If any pair is equal, return `true`.
- If no pair matched, return `false`.

```cpp
for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
        if (nums[i] == nums[j])
            return true;
return false;
```
- `for (int i = 0; i < n; i++)`: the outer loop picks the first number of each pair.
- `for (int j = i + 1; j < n; j++)`: the inner loop starts right after `i`, so we never compare a number with itself and never check the same pair twice.
- `if (nums[i] == nums[j])`: are these two numbers the same?
- `return true;`: yes, so there is a duplicate and we can stop.
- `return false;`: both loops finished without finding a match, so every number is unique.

**Why it's slow:** with `n` numbers this makes about `n × n / 2` comparisons. LeetCode allows up to 1,00,000 numbers, which is about 5 billion comparisons, far too slow.

Analogy: imagine checking whether two students in a class of 60 share a birthday by asking every student to compare with every other student one by one. That's 1,770 conversations for just 60 people.

## 4. Optimized logic
**Sort the list first.** After sorting, any repeated numbers sit right next to each other. So we only need to compare each number with the one just before it.

Steps:
- Sort `nums` in place (inside the same list, no new list).
- Walk from the second number to the end. If a number equals the one before it, return `true`.
- If the walk finishes, every number was different: return `false`.

Why not a hash set? A hash set is O(n) in theory, but on LeetCode it's slower in practice and much heavier on memory: every number becomes a separate node with extra pointers, plus a big bucket table. Sorting reuses the list we were already given, so it needs almost no extra memory, and modern sort is extremely fast on plain integers. That's why it does better on both of LeetCode's charts.

Analogy: to check whether two students in a class share a roll number, line everyone up in roll-number order. Now duplicates are standing shoulder to shoulder, and you just walk down the line once looking at each pair of neighbours.

## 5. Key concepts
- **Sorting (`std::sort`):** rearranges the list in increasing order in O(n log n) time. It helps because equal values become neighbours, so "is there a repeat anywhere?" becomes "is there a repeat next door?". Everyday analogy: sorting a pile of exam papers by roll number before checking for duplicates.
- **In-place:** `sort(nums.begin(), nums.end())` sorts the list we were handed instead of making a copy. It helps memory a lot: no extra array, no hash table. The catch is that the caller's list gets reordered, which LeetCode allows here.
- **Adjacent comparison:** after sorting, compare `nums[i]` with `nums[i - 1]`. One pass, no extra storage.
- **Big-O vs real speed:** O(n log n) sounds worse than O(n), but constants matter. A hash set does hashing, memory allocation and pointer chasing for every number; sorting integers is a tight loop over one block of memory that the CPU cache loves. For n up to 1,00,000, sorting usually wins on LeetCode.
- **Space vs time trade-off:** the hash set uses O(n) extra memory to get O(n) time. Sorting uses about O(log n) extra memory (for the sort's internal recursion) and O(n log n) time. Here the memory saving is huge and the time cost is small.
- **Early exit:** the moment we find a repeat, we return.

## 6. Code
```cpp
class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        sort(nums.begin(), nums.end());         // equal numbers end up side by side
        for (size_t i = 1; i < nums.size(); i++) {
            if (nums[i] == nums[i - 1]) {       // same as the one before it
                return true;
            }
        }
        return false;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer inside a class called `Solution`.
- `public:`: makes the function below usable from outside the class, so LeetCode can call it.
- `bool containsDuplicate(vector<int>& nums) {`: returns `bool` (true or false). It takes the list by reference (`&`), so no copy is made, and it lets us sort the original list in place.
- `sort(nums.begin(), nums.end());`: sorts the whole list from its first element (`begin()`) to the end (`end()`), smallest to largest. Equal numbers are now neighbours.
- `for (size_t i = 1; i < nums.size(); i++) {`: starts at position 1 because position 0 has no number before it. `size_t` is the unsigned type that `size()` returns, so no signed/unsigned warning.
- `if (nums[i] == nums[i - 1]) {`: is this number the same as the one right before it?
- `return true;`: yes, so there's a duplicate and we stop.
- `}`: closes the `if`.
- `}`: closes the `for` loop.
- `return false;`: no two neighbours matched, so every number is unique.
- `}`: closes the function.
- `};`: closes the class. The semicolon is required after a class in C++.

## 8. Dry run (`nums = [1, 2, 3, 1]`)
Start: `nums = [1, 2, 3, 1]`. After sorting: `[1, 1, 2, 3]`.

| i | nums[i - 1] | nums[i] | Equal? | Action |
|---|-------------|---------|--------|--------|
| 1 | 1 | 1 | **Yes** | return `true` |

Answer: `true`. Second example, `[1, 2, 3, 4]` is already sorted; the pairs (1,2), (2,3), (3,4) never match, so the answer is `false`.

## 9. Time and space complexity
| Approach | Time | Extra space |
|----------|------|-------------|
| Brute force | O(n²) | O(1) |
| Hash set | O(n) average | O(n), and heavy in practice |
| Sort + neighbours (our code) | O(n log n) | O(log n) for the sort's recursion |

On LeetCode, the hash set version landed around 115 MB in your submission; sorting in place avoids the hash table entirely, so it should land in the much lighter group on the memory chart. LeetCode's numbers change a little on every run, so treat the percentiles as rough.

## 10. Tricky parts
- **Start the loop at 1, not 0.** At `i = 0`, `nums[i - 1]` would read outside the list.
- **The input gets reordered.** That's fine on LeetCode. In real code, say so, or sort a copy if the caller needs the original order (which costs O(n) memory again).
- **Negative numbers and zero** sort normally, so they're fine.
- **A list of one number** skips the loop and correctly returns `false`.

## 11. Common mistakes
- Starting the loop at `i = 0` and reading `nums[-1]`, which is undefined behaviour.
- Forgetting to sort first, so neighbours tell you nothing.
- Comparing `nums[i]` with `nums[i + 1]` and looping all the way to `nums.size() - 1` without care, which reads past the end.
- Sorting a copy (`vector<int> copy = nums;`) "to be safe", which throws away the memory saving.
- Thinking O(n log n) must always be slower than O(n). On real hardware with these sizes, it often isn't.

## 12. Pattern
**Sort to bring equal things together.** Whenever a problem asks about duplicates, pairs or groups and you're allowed to reorder the input, sorting first often turns a hard search into a simple neighbour check. When you can't reorder, or need O(n), fall back to a hash set.

Related problems: 1. Two Sum (hash map), 15. 3Sum (sort + two pointers), 219. Contains Duplicate II, 128. Longest Consecutive Sequence, 26. Remove Duplicates from Sorted Array.

## 13. Memory trick
**"Line them up, then look next door."**

Picture the morning assembly. The PT teacher makes everyone stand in roll-number order. Now if two students have the same roll number, they're forced to stand shoulder to shoulder. The teacher walks down the line once, glancing only at each student and the one beside them. No register, no notebook, just the line itself.

## 14. Interview takeaway
How to talk through it out loud:
- **Restate and confirm:** "I need to return true if any value appears at least twice. Am I allowed to modify the input?" That question decides between sorting and a hash set.
- **Give the brute force:** "I can compare every pair with two loops. That's O(n²) time and O(1) space."
- **Give two better options:** "A hash set gives O(n) time but O(n) extra memory. Sorting in place gives O(n log n) time and almost no extra memory, and then duplicates are neighbours."
- **Pick one with a reason:** "If I can modify the input, I'd sort: it's simpler, uses far less memory, and in practice it's just as fast or faster for 10⁵ integers. If the order must be kept, I'd use the hash set."
- **Edge cases:** one element, all equal, all different, negative numbers.
- **What interviewers look for:** that you know both approaches and can explain the trade-off in plain words. Asking "can I modify the input?" before choosing shows you think like an engineer, not just a problem-solver.
