# 392. Is Subsequence (Easy)

## 1. Problem in simple words
You get two strings, `s` and `t`. Return `true` if you can get `s` by **deleting** some letters from `t` (maybe none) without changing the order of the letters that stay. Otherwise return `false`.

`s` has up to 100 letters, `t` up to 10,000, all lowercase. This is a two-pointer problem, like 125. Valid Palindrome and 88. Merge Sorted Array, but the two pointers walk through two different strings.

## 2. Example
```
s = "abc", t = "ahbgdc"  → true   (keep a, b, c:  [a] h [b] g d [c])
s = "axc", t = "ahbgdc"  → false  (there is no x in t)
s = "",    t = "abc"     → true   (delete everything)
s = "ba",  t = "ab"      → false  (the letters exist, but in the wrong order)
```

## 3. Brute force
A first idea: try every way of choosing letters from `t`, and see if any of them spells `s`.

Steps:
- Write a recursive function `go(i, j)`: can `s[i..]` be found in `t[j..]`?
- If `i` reached the end of `s`, yes. If `j` reached the end of `t`, no.
- Otherwise, either use `t[j]` (only if it equals `s[i]`) or skip it, and try both.

```cpp
bool go(const string& s, const string& t, int i, int j) {
    if (i == (int)s.size()) return true;
    if (j == (int)t.size()) return false;
    if (s[i] == t[j] && go(s, t, i + 1, j + 1)) return true;
    return go(s, t, i, j + 1);
}
bool isSubsequence(string s, string t) {
    return go(s, t, 0, 0);
}
```
- `bool go(const string& s, const string& t, int i, int j) {`: `i` is our position in `s`, `j` is our position in `t`. `const string&` means "use the original strings, read-only, no copy".
- `if (i == (int)s.size()) return true;`: every letter of `s` was matched. `(int)` turns the size (an unsigned number) into a normal `int` so the comparison doesn't warn.
- `if (j == (int)t.size()) return false;`: `t` ran out first.
- `if (s[i] == t[j] && go(s, t, i + 1, j + 1)) return true;`: option 1: use this letter of `t` to match `s[i]`, and try the rest.
- `return go(s, t, i, j + 1);`: option 2: skip this letter of `t`.
- `}`: end of the helper.
- `bool isSubsequence(string s, string t) {`: the main function.
- `return go(s, t, 0, 0);`: start at the beginning of both.
- `}`: end.

**Why it's slow:** when letters repeat (like `s = "aaaa…b"`, `t = "aaaa…a"`), it keeps branching "use it or skip it", and the number of tries grows explosively, exponential in the worst case.

Analogy: looking for the letters of a password hidden in a long sentence by trying every possible combination of highlighted letters, instead of just reading the sentence once with your finger on the next letter you need.

## 4. Optimized logic: one pass with a "next letter I need" pointer (greedy)
Read `t` from left to right once. Keep `i`, the index of the next letter of `s` you still need. Every time the current letter of `t` equals `s[i]`, move `i` forward. If `i` reaches the end of `s`, you're done.

Why it's safe to grab a match immediately: using the **earliest** possible match in `t` leaves the most of `t` for the letters still to come. Waiting for a later copy can never help.

Steps:
- `n = s.size()`, `i = 0`. If `n == 0`, return `true`.
- For each letter `c` in `t`: if `c == s[i]`, increase `i`; if `i` is now `n`, return `true` right away.
- After the loop, return `false`.

Why this helps:
- **Runtime:** one pass over `t`, O(|t|), at most 10,000 steps. The early `return true` can stop well before the end of `t`.
- **Memory:** two numbers. Taking the strings as `const string&` avoids copying them (LeetCode's default signature passes them by value, which copies up to 10,000 letters).

Analogy: a shopping list in aisle order. You walk through the store once; every time you pass the next item on your list, you grab it and look at the next line. When the list is done, you leave early.

## 5. Key concepts
- **Subsequence vs substring:** a substring must be one unbroken block ("bgd" in "ahbgdc"); a subsequence can skip letters but keeps the order ("abc"). Why it matters: it tells you gaps in `t` are fine. Analogy: a substring is one scene cut from a film; a subsequence is a highlight reel in the original order.
- **Two pointers on two sequences:** one index per string, each moving forward only. Why it helps: each letter is looked at once, so it's linear time. Analogy: two people reading two books side by side, each only turning pages forward.
- **Greedy earliest match:** take the first matching letter you see. Why it's correct: an earlier match leaves more room afterwards. Analogy: catching the first bus that goes your way; the later one can't get you there sooner.
- **Early exit:** stop as soon as all of `s` is matched. Why it helps: for a short `s` found early in a long `t`, you skip most of `t`. Analogy: leaving the shop when your list is done.
- **`const string&` (const reference):** `&` means the function works on the caller's string directly instead of a copy; `const` promises not to change it. Why it helps: no copy, so less time and memory. Analogy: reading a library book in the library instead of photocopying it first.
- **`size_t`:** an unsigned integer type that `.size()` returns. Why it helps: comparing `i` with `n` uses the same type, so the compiler gives no signed/unsigned warning.

## 6. Code
```cpp
class Solution {
public:
    bool isSubsequence(const string& s, const string& t) {
        size_t n = s.size(), i = 0;             // i = how many letters of s we have matched
        if (n == 0) return true;                // the empty string is in every string
        for (char c : t)                        // read t once, left to right
            if (c == s[i] && ++i == n)          // matched the next letter of s; was it the last?
                return true;                    // stop early: all of s found in order
        return false;                           // t ran out before s was fully matched
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: the function below can be called by LeetCode.
- `bool isSubsequence(const string& s, const string& t) {`: takes both strings by const reference (no copies) and returns `true` or `false`. LeetCode accepts this in place of its default `string s, string t`.
- `size_t n = s.size(), i = 0;             // i = how many letters of s we have matched`: `n` is the length of `s`; `i` counts matched letters, which is also the index of the next letter we need.
- `if (n == 0) return true;                // the empty string is in every string`: an empty `s` is always a subsequence. This check also makes sure `s[i]` below is never read on an empty string.
- `for (char c : t)                        // read t once, left to right`: a range-based for loop: `c` takes each letter of `t` in order.
- `if (c == s[i] && ++i == n)          // matched the next letter of s; was it the last?`: if `c` is the letter we need, `++i` moves to the next needed letter and gives the new value, which we compare with `n`. Because of `&&`, `++i` only runs when the letters match.
- `return true;                    // stop early: all of s found in order`: every letter of `s` was found.
- `return false;                           // t ran out before s was fully matched`: we finished `t` without matching everything. (If we had, we'd have returned inside the loop.)
- `}`: end of the function.
- `};`: end of the class.

Why `s[i]` is always safe inside the loop: `i` starts below `n`, and the moment it reaches `n` we return, so `s[i]` is only read while `i < n`.

## 8. Dry run (`s = "abc"`, `t = "ahbgdc"`)
| c (from t) | need s[i] | match? | i after |
|---|---|---|---|
| a | a | yes | 1 |
| h | b | no | 1 |
| b | b | yes | 2 |
| g | c | no | 2 |
| d | c | no | 2 |
| c | c | yes | 3 = n → return `true` |

For `s = "axc"`: `a` matches (i = 1), then no letter of `t` is `x`, the loop ends with i = 1 → `false`.

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (try use / skip) | exponential worst case | O(m) call stack | branches at every matching letter |
| Greedy two pointers (ours) | O(m) | O(1) | one pass, two counters |

`n` = length of `s`, `m` = length of `t`.
With `const string&` there's also no O(n + m) copy of the inputs.

**Follow-up (from the problem):** if you get billions of different `s` strings for the same `t`, precompute, for each letter, the sorted list of positions where it appears in `t`. Then each letter of `s` is found with a binary search (`upper_bound`) for the next position after the last one used: O(|s| log |t|) per query. For a single query, the simple pass above is faster and uses less memory.

## 10. Tricky parts
- **Empty `s`** is always `true`, even when `t` is empty too.
- **Empty `t` with non-empty `s`** is `false`.
- **Order matters:** `"ba"` is not a subsequence of `"ab"`.
- **Don't read `s[i]` when `s` is empty** (the `n == 0` check handles it).

## 11. Common mistakes
- Using `t.find(s)`: that searches for a substring (no gaps allowed).
- Checking only that every letter of `s` appears in `t` (with counts), ignoring order.
- Moving the pointer in `t` only on a match, so the loop never advances past a mismatch (infinite loop in a while-loop version).
- Writing `i++ == n` instead of `++i == n`: `i++` gives the old value, so the check is off by one.

## 12. Pattern
**Two pointers across two sequences, greedy matching.**

Other problems that use it:
- 88. Merge Sorted Array (two pointers on two arrays)
- 844. Backspace String Compare
- 1023. Camelcase Matching
- 524. Longest Word in Dictionary through Deleting (this check, done for many words)
- 792. Number of Matching Subsequences (the follow-up with many `s` strings)
- 1143. Longest Common Subsequence (a DP cousin, when you can delete from both)

## 13. Memory trick
**"Finger on the list, eyes on the shelf."**

Picture yourself walking down a supermarket aisle (`t`) with a shopping list (`s`) and your finger on the next item. Every time the shelf shows that item, you grab it and slide your finger down one line. If your finger falls off the bottom of the list, you're done. If the aisle ends first, something was missing.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need to know if `s` appears in `t` in order, with gaps allowed. Is an empty `s` a subsequence?" (Yes.)
2. **Brute force first:** "I could try every choice of letters from `t`, using or skipping each one. That's exponential."
3. **Spot the waste:** "I never need to skip a letter that matches what I'm looking for; taking the earliest match leaves the most room."
4. **The improvement:** "Greedy two pointers: walk `t` once, advance a pointer in `s` on each match, return true when it reaches the end. O(|t|) time, O(1) space."
5. **Edge cases:** empty `s`, empty `t`, letters in the wrong order, repeated letters.
6. **Follow-up:** "For many `s` strings against one `t`, I'd store each letter's positions in `t` and binary search for the next one, so each query is O(|s| log |t|)."
7. **What interviewers look for:** explaining why greedy is correct (not just that it works), avoiding string copies, and having a plan for the follow-up.
