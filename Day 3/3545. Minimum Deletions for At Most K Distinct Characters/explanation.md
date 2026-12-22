# 3545. Minimum Deletions for At Most K Distinct Characters (Easy)

Today's LeetCode Daily Question (22 Dec 2026).

## 1. Problem in simple words
You get a string `s` of lowercase letters and a number `k`. You may delete characters. You want the leftover string to use **at most `k` different letters**. What's the smallest number of characters you have to delete?

The key realisation: if you decide to get rid of a letter, you have to delete **every** copy of it (deleting only some copies leaves the letter in the string). So the question becomes: **which letters do we keep?** Keep the `k` letters that appear the most, and delete all the others.

## 2. Example
- `s = "abc"`, `k = 2` → `1`. Three letters, each appears once. Remove all of one letter (1 deletion).
- `s = "aabb"`, `k = 2` → `0`. Only two different letters already.
- `s = "yyyzz"`, `k = 1` → `2`. 'y' appears 3 times, 'z' twice. Keep 'y', delete both 'z's.

## 3. Brute force
Try every possible set of letters to keep (only sets with at most `k` letters), count how many characters you'd delete for each, and take the smallest.

Steps:
- For each subset of the letters present in `s`:
  - If it has more than `k` letters, skip it.
  - Count characters of `s` not in the subset: those are the deletions.
- Return the smallest count.

```cpp
int best = INT_MAX;
for (int mask = 0; mask < (1 << 26); mask++) {
    if (__builtin_popcount(mask) > k) continue;
    int del = 0;
    for (char c : s) if (!((mask >> (c - 'a')) & 1)) del++;
    best = min(best, del);
}
return best;
```
- `int best = INT_MAX;`: the best answer so far, starting "infinitely bad".
- `for (int mask = 0; mask < (1 << 26); mask++) {`: each number from 0 to 2²⁶ − 1 is a "mask": bit `j` is 1 if we keep letter `'a' + j`. This tries every possible set of letters.
- `if (__builtin_popcount(mask) > k) continue;`: `popcount` counts the 1-bits, which is how many letters we keep. More than `k` isn't allowed, so skip.
- `int del = 0;`: deletions for this choice.
- `for (char c : s) if (!((mask >> (c - 'a')) & 1)) del++;`: for each character, check its letter's bit; if we're not keeping that letter, it must be deleted.
- `best = min(best, del);`: remember the smallest.
- `return best;`: the answer.

**Why it's slow:** 2²⁶ is about 6.7 crore (67 million) masks, each scanning the string. That's far too slow, even though the string itself is tiny. It also checks lots of silly choices, like keeping letters that don't even appear.

Analogy: packing a suitcase that fits only `k` types of clothes by trying every possible combination of everything in your wardrobe, instead of just picking the types you have the most of.

## 4. Optimized logic
**Count each letter, keep the `k` most common letters, delete everything else.**

Why it's right: the cost of dropping a letter is exactly how many times it appears. To delete as little as possible, we drop the cheapest letters (the rarest ones) and keep the most frequent ones. This is a **greedy** choice: keeping a more common letter is never worse than keeping a rarer one.

Steps:
- Make an array `cnt[26]`, all zeros. For each character, add 1 to its letter's slot.
- Sort the 26 counts from biggest to smallest.
- The first `k` counts are the letters we keep. Add up the rest (positions `k` to 25): that's the number of deletions.
- Letters that never appear have count 0, so adding them changes nothing. Since `k ≤ 16`, the loop always stays inside the array, and if `k` is at least the number of distinct letters, the rest are all zeros and the answer is 0.

Why this helps:
- **Runtime:** one pass over the string (at most 16 characters) plus sorting 26 numbers. That's effectively instant.
- **Memory:** a fixed array of 26 ints on the stack. No `unordered_map` (which would allocate memory for each entry and hash every character) and no extra vectors. Small key range (26 letters), so a plain array is the fastest and lightest choice.
- **Sorting all 26:** we could collect only the non-zero counts, but sorting 26 fixed numbers is already tiny and keeps the code simple.
- **`string s` by value:** LeetCode's template passes the string by value, which makes a copy. Strings this short (≤ 16 chars) fit inside the string object itself ("small string optimization"), so the copy needs no extra heap memory. We keep LeetCode's signature as is.

Analogy: a fruit seller can keep only `k` kinds of fruit on the cart. They count how many of each kind they have, keep the `k` kinds with the most pieces, and give away the rest. The number of pieces given away is the smallest possible.

## 5. Key concepts
- **Frequency counting with a fixed array:** `cnt[c - 'a']++` turns each letter into an index 0 to 25 (`'a'` → 0, `'b'` → 1, ...). Analogy: 26 labelled jars, one per letter, and you drop a marble into the right jar for each character.
- **Greedy choice:** making the locally best decision (drop the rarest letters) gives the overall best answer, and we can prove it: swapping a kept rare letter for a dropped common letter never increases deletions. Analogy: when a shop has to clear shelf space, it removes the products with the fewest pieces in stock, because that's the least stock to move.
- **All-or-nothing deletion of a letter:** deleting some copies of a letter is pure waste, because the letter still counts as "distinct".
- **Sorting in descending order:** `sort(cnt, cnt + 26, greater<int>())` sorts a plain array; `greater<int>()` flips the order so the biggest comes first.
- **`int cnt[26] = {};`:** the `= {}` sets every slot to 0. Without it, the array would hold garbage values.

## 6. Code
```cpp
class Solution {
public:
    int minDeletion(string s, int k) {
        int cnt[26] = {};                 // how many times each letter appears
        for (char c : s) cnt[c - 'a']++;
        sort(cnt, cnt + 26, greater<int>());   // biggest counts first
        int del = 0;
        for (int i = k; i < 26; i++) del += cnt[i];   // delete every letter beyond the k biggest
        return del;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call the function.
- `int minDeletion(string s, int k) {`: takes the string and `k`, returns the minimum deletions. We keep LeetCode's signature; the string is short, so the copy is cheap (see section 4).
- `int cnt[26] = {};`: 26 counters, one per letter, all starting at 0. It lives on the stack, so there's no memory allocation.
- `for (char c : s) cnt[c - 'a']++;`: for each character, `c - 'a'` gives its position in the alphabet (characters are stored as numbers, and `'a'..'z'` are consecutive), and `++` adds one to that counter.
- `sort(cnt, cnt + 26, greater<int>());`: sort the counts from largest to smallest. `cnt` is the start of the array and `cnt + 26` is just past its end.
- `int del = 0;`: total deletions.
- `for (int i = k; i < 26; i++) del += cnt[i];`: positions `0` to `k-1` are the `k` most frequent letters, which we keep. Every count from position `k` onward is a letter we drop entirely, so we add its count. Zero counts (letters not in `s`) add nothing.
- `return del;`: the minimum number of deletions.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`s = "yyyzz"`, `k = 1`)
| Step | State |
|---|---|
| Count | cnt['y'] = 3, cnt['z'] = 2, all others 0 |
| Sort descending | [3, 2, 0, 0, ..., 0] |
| Keep first k = 1 | keep 3 (the 'y's) |
| Add the rest | 2 + 0 + ... + 0 = 2 |

Answer: `2`.

`s = "abc"`, `k = 2`: counts sorted are [1, 1, 1, 0, ...]. Keep the first two, add the rest: 1. Answer `1`.

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (all letter sets) | O(2²⁶ × n) | O(1) | tries every subset of the alphabet |
| Optimized | O(n + 26 log 26) = O(n) | O(26) = O(1) | count once, sort 26 numbers |

No time-vs-memory trade-off: the fixed array is both fastest and smallest.

## 10. Tricky parts
- **Deleting a letter means deleting all its copies:** that's what turns the problem into "pick letters to keep".
- **`k` larger than the number of distinct letters:** the leftover counts are all 0, so the answer is 0 automatically.
- **Sort direction:** sorting smallest-first and summing from index `k` would keep the rarest letters, which is wrong. Use `greater<int>()`, or sort ascending and sum the first `26 - k`.

## 11. Common mistakes
- Forgetting `= {}` on the array, so the counts start as random garbage.
- Using `unordered_map<char,int>` for just 26 letters (works, but slower and heavier).
- Thinking you can delete only some copies of a letter to reduce the distinct count.
- Returning the number of letters to remove instead of the number of characters.

## 12. Pattern
**Frequency count + greedy (keep the most frequent, drop the rest).** Also used in:
- 1338. Reduce Array Size to The Half
- 1481. Least Number of Unique Integers after K Removals
- 451. Sort Characters By Frequency
- 347. Top K Frequent Elements (your Day 1 problem)
- 1647. Minimum Deletions to Make Character Frequencies Unique

## 13. Memory trick
**"Count the jars, keep the k fullest, empty the rest."**
Picture 26 glass jars on a shelf, one for each letter, filled with marbles. You can only keep `k` jars on the shelf. Of course you keep the fullest ones, and the marbles in the jars you take down are your deletions.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Lowercase string, delete characters so at most k distinct letters remain, minimise deletions. Length ≤ 16, k ≤ 16."
2. **Brute force:** "Try every set of letters to keep with at most k letters; count deletions for each. Exponential in the alphabet size."
3. **Spot the waste:** "To remove a letter I must delete all of its copies, so each letter has a fixed 'removal cost' = its count. I just want to remove the cheapest ones."
4. **The improvement:** "Count with a 26-int array, sort descending, sum everything after the first k. O(n) time, O(1) space."
5. **Edge cases:** "k ≥ distinct letters (answer 0), all same letter, all letters different."
6. **What interviewers look for:** the insight that deletion is all-or-nothing per letter, a one-line justification of the greedy choice (swapping a kept rarer letter for a dropped commoner one never helps), and picking an array over a hash map for a small alphabet. A good follow-up answer: with a huge alphabet, use `nth_element` or a heap of size k instead of a full sort.
