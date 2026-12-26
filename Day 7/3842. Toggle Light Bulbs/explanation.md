# 3842. Toggle Light Bulbs (Easy) · Daily Question, 2026-12-26

## 1. Problem in simple words
There are 100 light bulbs, numbered 1 to 100, and all of them start **off**. You get a list `bulbs`. For each number `b` in the list, you press the switch of bulb `b`: if it was off it turns on, if it was on it turns off. At the end, return the numbers of the bulbs that are **on**, from smallest to biggest. If none are on, return an empty list. The list has at most 100 numbers, each between 1 and 100.

## 2. Example
- `bulbs = [10, 30, 20, 10]` → `[20, 30]` (bulb 10 is pressed twice, so it ends off)
- `bulbs = [100, 100]` → `[]`
- `bulbs = [5]` → `[5]`

## 3. Brute force
Keep a list of bulbs that are on. For each press, search the list: if the bulb is there, remove it; if not, add it. Sort the list at the end.

Steps:
- `onList` starts empty.
- For each `b`: look for `b` in `onList`. Found? Erase it. Not found? Add it.
- Sort `onList` and return it.

```cpp
vector<int> onList;
for (int b : bulbs) {
    auto it = find(onList.begin(), onList.end(), b);
    if (it != onList.end()) onList.erase(it);
    else onList.push_back(b);
}
sort(onList.begin(), onList.end());
return onList;
```
- `vector<int> onList;`: the bulbs that are currently on.
- `for (int b : bulbs) {`: go through every press.
- `auto it = find(onList.begin(), onList.end(), b);`: search the list for bulb `b`. `find` returns `end()` if it isn't there. `auto` lets the compiler figure out the type (an iterator, a "position" in the vector).
- `if (it != onList.end()) onList.erase(it);`: it was on, so remove it (turn it off).
- `else onList.push_back(b);`: it was off, so add it (turn it on).
- `}`: end of the loop.
- `sort(onList.begin(), onList.end());`: put the answer in ascending order.
- `return onList;`: the bulbs that are on.

**Why it's slow:** every press searches the list (up to `n` items) and `erase` shifts items left, so O(n²) in the worst case, plus a sort at the end. With only 100 presses this still runs fast, but it does far more work than needed and it's easy to get wrong.

Analogy: a watchman keeps a paper list of rooms with lights on. Every time someone flips a switch, he reads the whole list from the top to see if the room is already on it, crosses it out or writes it at the bottom, and at the end of the night rewrites the list in order.

## 4. Optimized logic
The bulb numbers are tiny (1 to 100), so use a **fixed-size switchboard**: an array `on[101]` of true/false, one slot per bulb. A press just flips that slot. Then walk the slots 1 to 100 in order and collect the bulbs that are on. Walking in order means the answer is already sorted, so no sort is needed.

Steps:
- `on[101]` all `false` (all bulbs off). Slot 0 is unused, so bulb `k` lives in slot `k`.
- For each `b`: `on[b] = !on[b]` (flip).
- For `k` from 1 to 100: if `on[k]`, add `k` to the answer.

Why this helps:
- **Runtime:** each press is one instant array flip, O(1). The final walk is exactly 100 steps. Total O(n + 100), with no searching, no erasing and no sorting.
- **Memory:** 101 bytes on the stack (one `bool` each), plus the answer. No hash set, no heap allocation for the switchboard.
- **Why not reserve the answer?** We don't know how many bulbs will be on until we look, and reserving 100 would waste memory when few are on. So we let `push_back` grow it; at most 100 numbers, that is cheap. (Your rules: reserve exactly or not at all.)

Analogy: a real switchboard on the wall with 100 labelled switches. Each press is one flick of the right switch, no searching. At the end you read the board from left to right and write down the lit ones, already in order.

## 5. Key concepts
- **Direct addressing (array as a map for small keys):** when keys are small whole numbers, use the key itself as the array index. Why it helps: no hashing and no searching, just jump straight to the slot. Analogy: hotel room 23's key hangs on hook number 23.
- **Toggling with `!`:** `on[b] = !on[b]` turns `true` into `false` and `false` into `true`. Analogy: pressing a pen's button: click in, click out.
- **Parity (odd/even count):** a bulb ends on exactly when it was pressed an **odd** number of times. This is the same idea as Day 7's 136. Single Number: pairs cancel. Analogy: if you step through a door twice, you end up where you started.
- **Getting sorted output for free:** walking the index from 1 to 100 visits bulbs in ascending order. Why it helps: no `sort` call. Analogy: reading seat numbers on a train from the front to the back gives them in order without sorting.
- **`bool on[101] = {};`:** a plain C++ array of 101 `bool`s. The `= {}` sets every slot to `false`. Without it, a local array holds garbage values.
- **Range-based for (`for (int b : bulbs)`):** "for every `b` in `bulbs`".

## 6. Code
```cpp
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        bool on[101] = {};                   // on[k] is true if bulb k is lit; all off at start
        for (int b : bulbs) on[b] = !on[b];  // flip bulb b
        vector<int> ans;
        for (int k = 1; k <= 100; k++)       // walk bulbs in order, so the answer comes out sorted
            if (on[k]) ans.push_back(k);
        return ans;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable from outside the class.
- `vector<int> toggleLightBulbs(vector<int>& bulbs) {`: takes the list of presses (by reference with `&`, so no copy) and returns the list of lit bulbs.
- `bool on[101] = {};                   // on[k] is true if bulb k is lit; all off at start`: our switchboard. 101 slots so we can use indexes 1 to 100 directly. `= {}` makes all of them `false`.
- `for (int b : bulbs) on[b] = !on[b];  // flip bulb b`: for each press, flip the matching switch.
- `vector<int> ans;`: the answer list, empty at first.
- `for (int k = 1; k <= 100; k++)       // walk bulbs in order, so the answer comes out sorted`: visit bulbs 1 to 100 in order.
- `if (on[k]) ans.push_back(k);`: if bulb `k` is lit, add its number to the answer.
- `return ans;`: the lit bulbs, already ascending. Returning a local vector is cheap: C++ moves it out instead of copying.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`bulbs = [10, 30, 20, 10]`)
Only the switches that change are shown.

| Press | b | on[b] before | on[b] after | Lit bulbs |
|---|---|---|---|---|
| 1 | 10 | false | true | {10} |
| 2 | 30 | false | true | {10, 30} |
| 3 | 20 | false | true | {10, 20, 30} |
| 4 | 10 | true | false | {20, 30} |

Walk `k = 1 … 100`: lit at `k = 20`, then `k = 30`. Answer: `[20, 30]`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (search list + sort) | O(n² + n log n) | O(n) | each press searches and erases; sort at the end |
| Hash set + sort | O(n log n) | O(n) | fast toggling, but hashing and a sort |
| Optimized (switchboard array) | O(n + 100) | O(100) | one flip per press, one ordered walk |

Here "100" is the fixed number of bulbs, so the switchboard is a constant 101 bytes. No real trade-off: the array is both the fastest and the smallest choice for keys this small.

## 10. Tricky parts
- **Bulb numbers start at 1**, so the array needs 101 slots (index 100 must exist). `bool on[100]` would overflow on bulb 100.
- **Pressed twice means off**, not "on twice". Only odd counts stay on.
- **Empty answer:** if every bulb was pressed an even number of times, return `[]`. Our loop naturally returns an empty vector.
- **Sorted order is required**, so don't collect bulbs in the order they were pressed.

## 11. Common mistakes
- Using `bool on[100]` and writing past the end for bulb 100.
- Declaring `bool on[101];` without `= {}`, so it starts with garbage.
- Returning bulbs in press order instead of ascending order.
- Using `set` or `unordered_set`: correct, but slower and more memory than needed for 100 keys.

## 12. Pattern
**Counting / toggling with a fixed-size array (direct addressing), plus parity.** Same counting-array idea as Day 1's 242. Valid Anagram and Day 6's 383. Ransom Note; same "pairs cancel" idea as today's 136. Single Number.

Other problems that use it:
- 242. Valid Anagram (count array of 26)
- 383. Ransom Note
- 1832. Check if the Sentence Is Pangram
- 2068. Check Whether Two Strings are Almost Equivalent
- 319. Bulb Switcher and 672. Bulb Switcher II (more bulb toggling)

## 13. Memory trick
**"Odd presses glow, even presses go."**

Picture a wall of 100 numbered switches in a school corridor. Students run past and each flicks the switch with their roll number. Flick once: light. Flick again: dark. At the end you walk from switch 1 to switch 100 and read off the glowing ones, already in order.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "There are 100 bulbs, all off. Each value toggles one bulb. Return the lit bulbs in ascending order. Values are 1 to 100, and the list has at most 100 items."
2. **Brute force:** "Keep a list of lit bulbs, search and erase or add per press, then sort: O(n²) worst case."
3. **Spot the waste:** "Keys are tiny and fixed. I don't need to search: I can jump straight to the bulb. And if I walk the bulbs in order at the end, the output is sorted for free."
4. **The improvement:** "A `bool` array of size 101, flip per press, then one walk from 1 to 100. O(n + 100) time, O(1) extra space since 100 is a constant."
5. **Edge cases:** "Same bulb pressed many times (only odd counts stay on), all toggles cancel (empty output), bulb 100 at the array's edge."
6. **What interviewers look for:** noticing the small key range and choosing an array over a hash set, the parity observation, and avoiding an unnecessary sort. A strong follow-up: "If bulbs went up to 10⁹, I'd use a hash set to toggle and sort the survivors at the end, O(n log n). With 64-bit masks I could also pack 100 bulbs into two `unsigned long long` words, but the bool array is clearer and just as fast here."
