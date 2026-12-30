# 205. Isomorphic Strings (Easy)

## 1. Problem in simple words
Two strings `s` and `t` of the same length are **isomorphic** if you can get `t` by replacing each character of `s` with another character, following one fixed rule:
- every copy of the same character in `s` must turn into the same character in `t`, and
- two different characters in `s` can't turn into the same character in `t`.

A character may map to itself. Return `true` if such a rule exists. Lengths go up to 50,000, and the strings can hold any printable ASCII character (letters, digits, symbols).

## 2. Example
- `s = "egg"`, `t = "add"` → `true` (e→a, g→d)
- `s = "foo"`, `t = "bar"` → `false` (o would have to become both a and r)
- `s = "paper"`, `t = "title"` → `true` (p→t, a→i, e→l, r→e)
- `s = "badc"`, `t = "baba"` → `false` (b→b and d→b: two letters can't share one target)

## 3. Brute force
Check every pair of positions `i` and `j`: if `s[i] == s[j]`, then `t[i]` must equal `t[j]`, and if `s[i] != s[j]`, then `t[i]` must differ from `t[j]`. In short, `(s[i] == s[j])` must always equal `(t[i] == t[j])`.

Steps:
- For each position `i`:
- For each later position `j`:
- If "same in s" doesn't match "same in t", return false.
- If no pair breaks the rule, return true.

```cpp
bool isIsomorphic(string s, string t) {
    int n = s.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if ((s[i] == s[j]) != (t[i] == t[j])) return false;
    return true;
}
```
- `bool isIsomorphic(string s, string t) {`: returns true or false.
- `int n = s.size();`: the length (both strings have it).
- `for (int i = 0; i < n; ++i)`: pick a first position.
- `for (int j = i + 1; j < n; ++j)`: pick every later position.
- `if ((s[i] == s[j]) != (t[i] == t[j])) return false;`: if the two characters are equal in one string but not in the other, the pattern is different, so no rule can work.
- `return true;`: every pair agreed.
- `}`: end of the function.

**Why it's slow:** it compares every pair, about n²/2 comparisons. For n = 50,000 that's about 1.25 billion checks, far too slow.

Analogy: to check that two classes follow the same seating pattern, you compare every possible pair of seats in both rooms, instead of just noting who sat where.

## 4. Optimized logic: remember where each character was last seen
Walk through both strings together. For the character `a = s[i]` and the character `b = t[i]`, ask: "when did I last see `a` in `s`, and when did I last see `b` in `t`?" If the mapping is consistent, those two answers are always the same: both new (never seen), or both last seen at the same position. If they differ, the patterns split, so return false. Then record position `i` for both.

Steps:
- Make two tables of size 256 (one slot per possible character), all 0. `0` means "never seen".
- For each position `i`:
  - Let `a = s[i]`, `b = t[i]`.
  - If `lastS[a] != lastT[b]`, return false.
  - Set `lastS[a] = lastT[b] = i + 1` (we store `i + 1` so that position 0 is not confused with "never seen").
- Return true.

Why this works: two characters are "partners" if they always appear at the same positions. Storing the last position for both and comparing checks the rule in both directions at once (s→t and t→s), so you don't need two separate maps.

Why this helps:
- **Runtime:** one pass, O(n), with two array lookups per character. Array lookups are much faster than hash maps.
- **Memory:** two fixed arrays of 256 ints (2 KB in total), no matter how long the strings are. That's O(1) extra space, and it lives on the stack, so there's no heap allocation.

Analogy: two dancers in a mirror routine. Instead of writing down every move, each just remembers "the last time I raised my hand was beat 4". If one says "beat 4" and the other says "beat 7", they're out of sync.

## 5. Key concepts
- **Mapping in both directions (a bijection):** each character of `s` goes to exactly one character of `t`, and no two characters of `s` share a target. Why it matters: checking only s→t misses cases like `"badc"`/`"baba"`. Analogy: a coat check where each coat gets one ticket and no two coats share a ticket.
- **Direct-address array instead of a hash map:** a character is a small number (0 to 255), so it can be an index into an array. Why it helps: no hashing, no heap memory, fastest possible lookup. Analogy: lockers numbered 0 to 255; you go straight to locker 97 for `'a'`.
- **"Last seen" trick:** comparing the last positions checks both directions at once. Why it helps: one test instead of two maps. Analogy: two friends comparing the date they last visited the same café.
- **Storing `i + 1`:** 0 is reserved to mean "never seen". If we stored `i`, the character at position 0 would look unseen.
- **`unsigned char`:** a plain `char` can be negative on some systems for characters above 127, and a negative index would crash. Converting to `unsigned char` keeps the index between 0 and 255.
- **`int arr[256] = {};`:** the `= {}` sets every slot to 0. Without it the array holds garbage.

## 6. Code
```cpp
class Solution {
public:
    bool isIsomorphic(string s, string t) {
        int lastS[256] = {}, lastT[256] = {};  // last position (+1) each char was seen, 0 = never
        for (int i = 0, n = s.size(); i < n; ++i) {
            unsigned char a = s[i], b = t[i];  // unsigned so the index is never negative
            if (lastS[a] != lastT[b]) return false;  // the pair's histories differ
            lastS[a] = lastT[b] = i + 1;       // both seen together here
        }
        return true;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call the function.
- `bool isIsomorphic(string s, string t) {`: takes the two strings and returns `true` or `false`. (This is LeetCode's given signature.)
- `int lastS[256] = {}, lastT[256] = {};  // last position (+1) each char was seen, 0 = never`: two arrays with one slot per possible character, all set to 0. `lastS[c]` is where character `c` was last seen in `s`, plus one.
- `for (int i = 0, n = s.size(); i < n; ++i) {`: walk every position. `n = s.size()` is computed once, at the start, instead of every loop.
- `unsigned char a = s[i], b = t[i];  // unsigned so the index is never negative`: the two characters at this position, as numbers from 0 to 255.
- `if (lastS[a] != lastT[b]) return false;  // the pair's histories differ`: if `a` and `b` were not last seen at the same position, they aren't partners, so the strings can't be isomorphic.
- `lastS[a] = lastT[b] = i + 1;       // both seen together here`: record that both were seen now. The chained `=` sets both to `i + 1`.
- `}`: end of the loop.
- `return true;`: no conflict anywhere.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`s = "paper"`, `t = "title"`)
Only the slots that change are shown.

| i | a | b | lastS[a] | lastT[b] | Equal? | After update |
|---|---|---|---|---|---|---|
| 0 | p | t | 0 | 0 | yes | lastS[p]=1, lastT[t]=1 |
| 1 | a | i | 0 | 0 | yes | lastS[a]=2, lastT[i]=2 |
| 2 | p | t | 1 | 1 | yes | lastS[p]=3, lastT[t]=3 |
| 3 | e | l | 0 | 0 | yes | lastS[e]=4, lastT[l]=4 |
| 4 | r | e | 0 | 0 | yes | lastS[r]=5, lastT[e]=5 |

Answer: `true`.

Now `s = "badc"`, `t = "baba"`: at `i = 2`, `a = 'd'` (never seen, 0) and `b = 'b'` (seen at position 0, so 1). `0 != 1`, so return `false`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (all pairs) | O(n²) | O(1) | compares every pair of positions |
| Two hash maps (s→t and t→s) | O(n) | O(k) on the heap | k = number of different characters, plus hashing cost |
| Two "last seen" arrays (ours) | O(n) | O(1), 2 KB | one pass, direct array lookups |

No trade-off here: the array version wins on both time and memory.

## 10. Tricky parts
- **Both directions matter.** `"badc"` → `"baba"` looks fine if you only check that each letter of `s` keeps one target. You must also check that no two letters share a target.
- **Not only lowercase letters.** The input can be any ASCII character, so use 256 slots, not 26.
- **Position 0.** Store `i + 1`, or the first character looks "never seen".
- **Negative `char`.** Use `unsigned char` for indexing.

## 11. Common mistakes
- Using one map from `s` to `t` only, which wrongly returns true for `"badc"`, `"baba"`.
- Using a size-26 array and `c - 'a'`, which breaks on digits and symbols.
- Forgetting `= {}`, so the arrays start with random values.
- Comparing characters instead of positions, which gets messy and buggy.

## 12. Pattern
**Character-to-character mapping with fixed-size arrays (pattern matching).** Whenever two sequences must follow "the same shape", map each item to its partner, or to the place it was last seen.

Other problems that use it:
- 290. Word Pattern (same idea with words instead of characters)
- 890. Find and Replace Pattern
- 242. Valid Anagram (fixed-size count array)
- 383. Ransom Note (fixed-size count array)

## 13. Memory trick
**"Same history, same partner."**

Picture two diaries, one for `s` and one for `t`. Each character writes the page number of its last appearance. At every step, the two characters standing side by side open their diaries. If the page numbers don't match, they've never been partners, and the game is over.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Each character in s must always map to the same character in t, and two different characters can't map to the same one. Strings have the same length. Which characters can appear?" (Answer: any ASCII.)
2. **Brute force first:** "For every pair of positions, equality in s must match equality in t. That's O(n²)."
3. **Spot the waste:** "I only need to remember, for each character, what it's paired with or where I last saw it."
4. **The improvement:** "Two arrays of 256 storing the last position plus one. If the two characters at index i have different last positions, return false. O(n) time, O(1) space."
5. **Mention the common version:** "Two hash maps, one each way, also work. Arrays are faster because the alphabet is small."
6. **Edge cases:** single character, all same characters, characters mapping to themselves, the `"badc"`/`"baba"` case.
7. **What interviewers look for:** that you check both directions (this is the trap), and that you choose a fixed-size array because the character range is small. Mentioning 290. Word Pattern as a follow-up shows you see the pattern.
