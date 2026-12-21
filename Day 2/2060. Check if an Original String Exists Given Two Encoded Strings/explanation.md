# 2060. Check if an Original String Exists Given Two Encoded Strings (Hard) — today's Daily Question

## 1. Problem in simple words
Someone took a word made of small letters, cut it into pieces, and replaced some pieces with their **length** (as digits). For example `"abcdefghijklmnop"` can become `"ab121p"` (the pieces `"cdefghijklmn"`, `"o"` became `"12"`, `"1"`).

You get two such encoded strings, `s1` and `s2`. Could they both have come from the **same** original word? Return `true` or `false`.

Think of each digit-number as "this many unknown letters" (wildcards). Each letter is one fixed letter. We need the two to line up: same total length, and wherever both have a real letter at the same position, the letters must match.

Extra rule: a run of digits like `"123"` can be read as `1,2,3` or `12,3` or `1,23` or `123`, because the encoder could have put several numbers next to each other. Runs are at most 3 digits long, so a single number is at most 999.

## 2. Example
- `s1 = "internationalization"`, `s2 = "i18n"` → `true`. `i`, then 18 unknown letters, then `n` fits the 20-letter word.
- `s1 = "l123e"`, `s2 = "44"` → `true`. `"l123e"` can mean `l` + 1 + 2 + 3 unknown + `e` = 8 letters, and `"44"` = 4 + 4 = 8 unknown letters. `"leetcode"` works for both.
- `s1 = "a5b"`, `s2 = "c5b"` → `false`. The first letter must be `a` for one and `c` for the other.

## 3. Brute force
Expand both strings into every possible "pattern" (letters plus `?` for each unknown letter), then compare every pattern of `s1` with every pattern of `s2`.

Steps:
- For each digit run, try every way to split it into numbers, and write that many `?`.
- Collect all patterns for `s1` and for `s2`.
- For each pair: same length, and at every position either one side is `?` or the letters match.

```cpp
void expand(const string& s, int i, string cur, vector<string>& out) {
    if (i == (int)s.size()) { out.push_back(cur); return; }
    if (!isdigit(s[i])) { expand(s, i + 1, cur + s[i], out); return; }
    int v = 0;
    for (int p = i; p < (int)s.size() && isdigit(s[p]); p++) {
        v = v * 10 + (s[p] - '0');
        expand(s, p + 1, cur + string(v, '?'), out);
    }
}
```
- `if (i == (int)s.size()) { out.push_back(cur); return; }`: we've read the whole string, so `cur` is one finished pattern.
- `if (!isdigit(s[i])) { expand(s, i + 1, cur + s[i], out); return; }`: a letter is copied as it is.
- `int v = 0;`: the number we are reading.
- `for (int p = i; p < (int)s.size() && isdigit(s[p]); p++) {`: try taking 1, 2, or 3 digits as one number.
- `v = v * 10 + (s[p] - '0');`: build the number digit by digit (`'7' - '0'` is 7).
- `expand(s, p + 1, cur + string(v, '?'), out);`: write `v` question marks and continue after these digits.

Then compare every pattern of `s1` with every pattern of `s2` character by character.

**Why it's slow:** patterns can be up to tens of thousands of characters long (`999` alone is 999 `?`s), and the number of ways to split digit runs multiplies across the string. Comparing every pair of patterns explodes. Fine for tiny tests (we used it to cross-check our solution), hopeless for length 40.

Analogy: two friends each describe a secret word using clues like "starts with i, then 18 letters, then n". The brute force is writing out every possible word each clue could describe and comparing the two lists word by word.

## 4. Optimized logic
**Walk through both strings at the same time and only remember how far one side is "ahead" of the other.** This is DFS with memoization (top-down dynamic programming).

The state is `(i, j, diff)`:
- `i` = where we are in `s1`, `j` = where we are in `s2`,
- `diff` = (letters of the original word covered by `s1` so far) − (letters covered by `s2` so far).

If `diff > 0`, `s1` has placed some unknown letters that `s2` hasn't caught up with yet. If `diff < 0`, it's the other way round. We don't need to know *what* those unknown letters are — only *how many*, because unknowns match anything.

Rules, in order:
1. **Both strings finished:** success only if `diff == 0` (same total length).
2. **`s1` has a digit:** try reading 1, 2 or 3 digits as a number `val`, and continue with `diff + val`.
3. **`s2` has a digit:** same, continue with `diff - val`.
4. **Both at letters (or one at its end):**
   - `diff > 0`: `s1` is ahead with unknowns, so `s2`'s letter fills one of them: `j + 1`, `diff - 1`.
   - `diff < 0`: `s2` is ahead, so `s1`'s letter fills one: `i + 1`, `diff + 1`.
   - `diff == 0`: both are at the same position with real letters, so they must be equal: `i + 1`, `j + 1`.

**Memoization:** many different paths reach the same `(i, j, diff)`. We remember every state that already failed, so we never explore it twice. We only need to remember failures: the first time any path succeeds, we return `true` all the way up and stop.

Why `diff` stays between −999 and 999: `s1` only reads a new number when it's not ahead (it starts at 0, or right after one of its letters was used, which only happens when `diff ≤ 0`). So adding at most 999 keeps it ≤ 999. The same holds for `s2` on the negative side. That bounds the number of states to about 41 × 41 × 1,999 ≈ 33 lakh.

Why this helps runtime and memory:
- **Runtime:** each state is solved at most once, and each does at most 3 tries. Real tests finish in well under a millisecond.
- **Memory:** we store a `vector<bool>`, which packs 8 states into one byte, sized *exactly* `(n1 + 1) × (n2 + 1) × 1999`. For the biggest input that's about 420 KB, instead of 3.3 MB with one byte per state, and much less for shorter inputs. We also `move()` the strings into the class instead of copying them.

Analogy: two people walk along two different ladders. Some rungs are labelled with a letter, some say "skip 12 steps". Instead of writing out every step, they just keep one number: "how many steps ahead is ladder 1 compared to ladder 2?" Whenever they're level and both on lettered rungs, the letters must match. And they keep a notebook of "situations we already tried that went nowhere".

## 5. Key concepts
- **Wildcard counting:** a number means "that many letters we can't see". Unknown letters match anything, so only their *count* matters. Analogy: a train ticket that says "seat for 3 people" — you don't care who sits, only how many.
- **State `(i, j, diff)`:** the smallest set of facts that fully describes "where we are". Choosing a small state is the heart of DP. Analogy: in a cricket chase you only need runs needed, balls left and wickets left — not the whole scorecard.
- **DFS (depth-first search) with early exit:** try one option fully before trying the next, and return `true` as soon as any option works.
- **Memoization of failures:** a table that marks states we've already proved impossible. Analogy: crossing out dead-end streets on your map so you never walk them again.
- **Digit splitting:** `"123"` can mean 1,2,3 / 12,3 / 1,23 / 123. Reading 1 to 3 digits at each step, and letting the next call read the rest, covers all splits.
- **`vector<bool>`:** a special C++ vector that stores each true/false in a single bit. Here it cuts memory by 8 times, which matters for LeetCode's memory chart.
- **`move()`:** hands over a string's contents instead of copying them. The parameters are ours to give away, so `a = move(s1)` is free.
- **Flattened 3D index:** instead of a 3D array, `key()` turns `(i, j, diff)` into one number, so we can use one flat vector with no wasted space.

## 6. Code
```cpp
class Solution {
    string a, b;               // the two encoded strings
    int n1 = 0, n2 = 0;
    vector<bool> failed;       // failed[(i, j, diff)] = already proved impossible

    // diff = (letters s1 has covered) - (letters s2 has covered), in [-999, 999]
    int key(int i, int j, int diff) const {
        return (i * (n2 + 1) + j) * 1999 + (diff + 999);
    }

    bool dfs(int i, int j, int diff) {
        if (i == n1 && j == n2) return diff == 0;   // both finished: lengths must agree
        int k = key(i, j, diff);
        if (failed[k]) return false;                // seen this state, it failed
        failed[k] = true;                           // mark now; a true answer ends the search anyway

        if (i < n1 && isdigit(a[i])) {              // s1 has a number: try 1, 2 or 3 digits of it
            for (int p = i, val = 0; p < n1 && isdigit(a[p]); p++) {
                val = val * 10 + (a[p] - '0');
                if (dfs(p + 1, j, diff + val)) return true;
            }
            return false;
        }
        if (j < n2 && isdigit(b[j])) {              // s2 has a number: same idea
            for (int p = j, val = 0; p < n2 && isdigit(b[p]); p++) {
                val = val * 10 + (b[p] - '0');
                if (dfs(i, p + 1, diff - val)) return true;
            }
            return false;
        }
        // both sides are at a letter (or at the end)
        if (diff > 0) return j < n2 && dfs(i, j + 1, diff - 1);  // s2's letter fills s1's gap
        if (diff < 0) return i < n1 && dfs(i + 1, j, diff + 1);  // s1's letter fills s2's gap
        return i < n1 && j < n2 && a[i] == b[j] && dfs(i + 1, j + 1, 0);  // letters must match
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = move(s1);
        b = move(s2);
        n1 = (int)a.size();
        n2 = (int)b.size();
        failed.assign((size_t)(n1 + 1) * (n2 + 1) * 1999, false);  // exactly the states we need
        return dfs(0, 0, 0);
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects. Members written before `public:` are private: only our own functions can use them.
- `string a, b;`: copies of the two encoded strings, stored in the class so `dfs` can read them without passing them every time.
- `int n1 = 0, n2 = 0;`: their lengths.
- `vector<bool> failed;`: one bit per state; `true` means "we already tried this state and it can't succeed".
- `// diff = ...`: a reminder of what `diff` means.
- `int key(int i, int j, int diff) const {`: turns the three numbers of a state into one index. `const` promises this function doesn't change the object.
- `return (i * (n2 + 1) + j) * 1999 + (diff + 999);`: `i * (n2 + 1) + j` numbers the `(i, j)` pairs; multiplying by 1999 leaves room for every `diff`; `diff + 999` shifts −999..999 to 0..1998 so it's never negative.
- `}`: end of `key`.
- `bool dfs(int i, int j, int diff) {`: can the rest of `s1` from `i` and the rest of `s2` from `j` still match, given `s1` is `diff` letters ahead?
- `if (i == n1 && j == n2) return diff == 0;`: both strings are used up; they match only if they covered the same number of letters.
- `int k = key(i, j, diff);`: the index of this state.
- `if (failed[k]) return false;`: we've been here before and it didn't work.
- `failed[k] = true;`: mark it now. If it turns out `true`, the whole search returns `true` immediately, so the mark never misleads us.
- `if (i < n1 && isdigit(a[i])) {`: `s1` is at a digit.
- `for (int p = i, val = 0; p < n1 && isdigit(a[p]); p++) {`: read the digit run one more digit at a time; `val` is the number so far.
- `val = val * 10 + (a[p] - '0');`: add the next digit to the number.
- `if (dfs(p + 1, j, diff + val)) return true;`: use this number as `val` unknown letters for `s1`, and continue after it. If that works, we're done.
- `}`: end of the digit loop.
- `return false;`: no way of reading this number worked.
- `}`: end of the `s1` digit case.
- `if (j < n2 && isdigit(b[j])) {`: `s2` is at a digit (and `s1` isn't).
- `for (int p = j, val = 0; p < n2 && isdigit(b[p]); p++) {`: same digit-reading loop for `s2`.
- `val = val * 10 + (b[p] - '0');`: build the number.
- `if (dfs(i, p + 1, diff - val)) return true;`: `s2` covers `val` more letters, so `diff` goes down by `val`.
- `}`: end of the loop.
- `return false;`: no reading worked.
- `}`: end of the `s2` digit case.
- `// both sides are at a letter (or at the end)`: from here, neither side is at a digit.
- `if (diff > 0) return j < n2 && dfs(i, j + 1, diff - 1);`: `s1` has unknown letters waiting. `s2`'s next letter fills one of them. If `s2` has nothing left, it's impossible (`j < n2` is false).
- `if (diff < 0) return i < n1 && dfs(i + 1, j, diff + 1);`: the mirror case: `s1`'s letter fills one of `s2`'s unknowns.
- `return i < n1 && j < n2 && a[i] == b[j] && dfs(i + 1, j + 1, 0);`: level with each other and both at real letters: they must exist and be equal, then move both forward. `&&` stops at the first false, so we never read past the end.
- `}`: end of `dfs`.
- `public:`: the function below is the one LeetCode calls.
- `bool possiblyEquals(string s1, string s2) {`: the entry point.
- `a = move(s1);`: take over `s1`'s characters without copying them.
- `b = move(s2);`: same for `s2`.
- `n1 = (int)a.size();`: length of `s1` as a normal int.
- `n2 = (int)b.size();`: length of `s2`.
- `failed.assign((size_t)(n1 + 1) * (n2 + 1) * 1999, false);`: make exactly one bit per possible state, all `false`. `(size_t)` makes the multiplication use a big unsigned type.
- `return dfs(0, 0, 0);`: start at the beginning of both strings, level with each other.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`s1 = "l123e"`, `s2 = "44"`)
| Call | i (s1 char) | j (s2 char) | diff | What happens |
|---|---|---|---|---|
| 1 | 0 (`l`) | 0 (`4`) | 0 | s1 at a letter, s2 at a digit → read `4` → diff 0 − 4 = −4 (also could try `44`) |
| 2 | 0 (`l`) | 1 (`4`) | −4 | s2 at a digit → read `4` → diff −8 |
| 3 | 0 (`l`) | 2 (end) | −8 | both at letter/end, diff < 0 → s1's `l` fills a gap → diff −7 |
| 4 | 1 (`1`) | 2 (end) | −7 | s1 at a digit → try `1` → diff −6 |
| 5 | 2 (`2`) | 2 (end) | −6 | try `2` → diff −4 |
| 6 | 3 (`3`) | 2 (end) | −4 | try `3` → diff −1 |
| 7 | 4 (`e`) | 2 (end) | −1 | diff < 0 → `e` fills the last gap → diff 0 |
| 8 | 5 (end) | 2 (end) | 0 | both finished, diff 0 → **true** |

The `true` travels back up through every call, and the answer is `true`. Notice we never needed to know the hidden letters: only how many there were.

## 9. Time and space complexity
Let `n1`, `n2` be the lengths (≤ 40) and `D` = 1,999 possible `diff` values.

| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (expand patterns) | exponential | huge (patterns up to ~40,000 chars, many of them) | every split of every digit run, every pair compared |
| DFS + memo (ours) | O(n1 × n2 × D × 3) | O(n1 × n2 × D) bits + O(n1 + n2) recursion | each state solved once, ≤ 3 tries each |

Time-vs-memory trade-off: storing `failed` as a `vector<bool>` (bits) uses 8 times less memory than a `vector<char>` (bytes). Reading a bit costs a tiny bit more than reading a byte, but with so few states actually visited, the memory saving matters far more on LeetCode's charts. We only allocate the states this input can reach, never a fixed 41 × 41 × 2000 block.

## 10. Tricky parts
- **Splitting digit runs:** `"12"` can be 12 or 1 + 2 = 3. You must try every prefix of the run, not just the whole number.
- **`diff` can be negative:** that's why we add 999 before using it as an index.
- **Only memoize failures, and mark before recursing:** marking first is safe because a successful path ends the whole search.
- **Running out:** if one side is ahead but the other string is finished, that's a fail (`j < n2` / `i < n1` checks).
- **Digits are 1–9 only:** no zeros, so a number never has a leading zero and is never 0.

## 11. Common mistakes
- Reading the whole digit run as one number only (fails `"l123e"` vs `"44"` if you only try 123).
- Comparing letters when `diff != 0` — when one side is ahead, a letter is matched against an unknown, so any letter is fine.
- Forgetting to bound or offset `diff`, causing negative indexes.
- Using a `map` or `unordered_map` with a string key for memo — works, but far slower and heavier.
- Allocating a fixed `bool memo[41][41][2000]` on the stack every call or as a byte array — 3.3 MB, poor on the memory chart.

## 12. Pattern
**Two-string DP / DFS with memo, plus an extra "offset" dimension.** Also used in:
- 10. Regular Expression Matching
- 44. Wildcard Matching
- 72. Edit Distance
- 97. Interleaving String
- 408. Valid Word Abbreviation (an easy cousin of this one)

## 13. Memory trick
**"Count the blanks, match the letters, remember the dead ends."**
Picture two people laying tiles side by side on two paths. Some tiles have letters, some are blank. They keep one number on a chalkboard: "how many blank tiles is path 1 ahead?" When they're level and both holding a letter tile, the letters must match. Every time a situation leads nowhere, they write it on a "dead ends" list on the wall so they never try it again.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Numbers mean that many unknown letters, digit runs can be split in any way, and runs are at most 3 digits. I need to know if some original string fits both encodings."
2. **Brute force:** "Expand every possible pattern for both strings and compare. That's exponential and patterns can be very long."
3. **Spot the waste:** "I don't care *which* letters are hidden, only *how many*. And many different splits lead to the same position with the same difference in length."
4. **The improvement:** "DFS over the state (i, j, diff) where diff is how many letters s1 is ahead. Digits change diff; letters either fill the other side's gap or must match when diff is 0. Memoize failed states. diff stays within ±999, so there are about 41 × 41 × 2000 states, each with up to 3 transitions."
5. **Edge cases:** "Both strings end with diff not zero, one string runs out while the other is ahead, multi-digit splits like `123`, mismatched first letters."
6. **What interviewers look for:** a clear state definition and a justification of its bounds (why ±999), the insight that only the count of unknowns matters, and careful handling of the transitions. Even if you don't finish the code, explaining the state and transitions well shows strong DP thinking. Mention `vector<bool>` and exact sizing if they ask about memory.
