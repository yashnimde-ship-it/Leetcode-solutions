# 3. Longest Substring Without Repeating Characters (Medium)

## 1. Problem in simple words
You get a string `s`. Find the length of the longest **continuous** piece of it (a substring) in which no character appears twice.

## 2. Example
- `s = "abcabcbb"` → `3`. The answer piece is `"abc"`.
- `s = "bbbbb"` → `1`. The best is `"b"`.
- `s = "pwwkew"` → `3`. The best is `"wke"`. (`"pwke"` is not continuous, so it doesn't count.)
- `s = ""` → `0`.

## 3. Brute force
Try every starting point, and grow the piece to the right until a character repeats.

Steps:
- For each start `i`:
  - Make an empty set of seen characters.
  - Move `j` from `i` to the right. If `s[j]` is already in the set, stop. Otherwise add it and update the best length `j - i + 1`.

```cpp
int best = 0;
for (int i = 0; i < n; i++) {
    set<char> seen;
    for (int j = i; j < n; j++) {
        if (seen.count(s[j])) break;
        seen.insert(s[j]);
        best = max(best, j - i + 1);
    }
}
return best;
```
- `int best = 0;`: longest length found so far.
- `for (int i = 0; i < n; i++) {`: try every starting position.
- `set<char> seen;`: characters inside the current piece.
- `for (int j = i; j < n; j++) {`: grow the piece one character at a time.
- `if (seen.count(s[j])) break;`: this character is already in the piece, so the piece can't grow further.
- `seen.insert(s[j]);`: add the new character.
- `best = max(best, j - i + 1);`: the piece from `i` to `j` is valid; maybe it's the longest.
- `return best;`: the answer.

**Why it's slow:** for each start we may re-scan many characters we already checked from the previous start. With up to 50,000 characters, that's a lot of repeated work, plus building a fresh set every time.

Analogy: reading a long row of coloured beads, you start at bead 1 and count until a colour repeats. Then you go back to bead 2 and count again from scratch, even though you just saw those beads.

## 4. Optimized logic
**Sliding window with a "last seen position" table.** Keep a window `s[start..i]` that never contains a repeat. Move `i` forward one step at a time. If the new character was already seen *inside* the window, jump `start` to just after its previous position. The window only ever moves forward.

Steps:
- `lastSeen[c]` = (last index where `c` appeared) + 1, or 0 if never seen. The `+1` lets 0 mean "not seen" and also gives us exactly the new start position.
- For each `i`:
  - If `lastSeen[s[i]] > start`, that copy is inside the window, so set `start = lastSeen[s[i]]`.
  - Record `lastSeen[s[i]] = i + 1`.
  - Update `best` with `i - start + 1`.

Why this helps:
- **Runtime:** O(n). Each character is processed once, and `start` jumps directly instead of shrinking one step at a time.
- **Memory:** a fixed array of 128 ints (512 bytes) instead of a hash set or `unordered_map`. Characters are ASCII (letters, digits, symbols, spaces), so 128 slots cover all of them. Array lookups are much faster than hashing and use no dynamic memory, which is why this scores well on both LeetCode charts.

Analogy: you hold a magnifying frame over the bead row. You slide the right edge forward one bead at a time. When a colour repeats, you don't restart: you jump the left edge to just past the old bead of that colour, using a notebook where you wrote down where each colour was last seen.

## 5. Key concepts
- **Substring:** a continuous piece of the string. Skipping characters is not allowed.
- **Sliding window:** two boundaries (`start` and `i`) that both only move forward, keeping a valid piece between them. Analogy: a train window: as the train moves, new scenery enters on one side and old scenery leaves on the other.
- **Last-seen table:** an array indexed by the character's code. `lastSeen['a']` tells where `'a'` was last. Analogy: a register at the gate noting when each person last entered.
- **Fixed-size array over hash map:** when keys are small (0 to 127), a plain array is faster and lighter than `unordered_map`. No hashing, no node allocation.
- **`unsigned char` index:** we convert the character to `unsigned char` so its code is between 0 and 255 and never negative, which keeps the array access safe.
- **Jump, don't crawl:** `start = lastSeen[c]` moves the left edge straight to the right place, instead of removing characters one by one.

## 6. Code
```cpp
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int lastSeen[128] = {0};  // lastSeen[c] = (last index of c) + 1, 0 = not seen
        int best = 0, start = 0;  // window is s[start..i]
        for (int i = 0; i < (int)s.size(); i++) {
            unsigned char c = s[i];
            if (lastSeen[c] > start) start = lastSeen[c];  // jump past the old copy
            lastSeen[c] = i + 1;                           // record this position
            if (i - start + 1 > best) best = i - start + 1;  // window length
        }
        return best;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: so LeetCode can call the function.
- `int lengthOfLongestSubstring(string s) {`: returns the length of the longest piece with no repeats.
- `int lastSeen[128] = {0};`: 128 slots, one per ASCII character, all set to 0 ("not seen yet"). It lives on the stack: no heap memory at all.
- `int best = 0, start = 0;`: `best` is the longest length so far; `start` is the left edge of the window.
- `for (int i = 0; i < (int)s.size(); i++) {`: `i` is the right edge, moving through every character. `(int)` avoids comparing signed and unsigned numbers.
- `unsigned char c = s[i];`: the current character, as a non-negative number we can use as an index.
- `if (lastSeen[c] > start) start = lastSeen[c];`: if `c` was last seen inside the window, move the left edge to just after it. If it was seen before `start`, it's outside the window and doesn't matter.
- `lastSeen[c] = i + 1;`: remember this position (plus one).
- `if (i - start + 1 > best) best = i - start + 1;`: the window `start..i` has length `i - start + 1`; keep it if it's the longest.
- `}`: end of the loop.
- `return best;`: the longest length found.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`s = "abcabcbb"`)
| i | char | lastSeen[char] before | start after | lastSeen[char] after | window | best |
|---|---|---|---|---|---|---|
| 0 | a | 0 | 0 | 1 | "a" | 1 |
| 1 | b | 0 | 0 | 2 | "ab" | 2 |
| 2 | c | 0 | 0 | 3 | "abc" | 3 |
| 3 | a | 1 (> 0) | 1 | 4 | "bca" | 3 |
| 4 | b | 2 (> 1) | 2 | 5 | "cab" | 3 |
| 5 | c | 3 (> 2) | 3 | 6 | "abc" | 3 |
| 6 | b | 5 (> 3) | 5 | 7 | "cb" | 3 |
| 7 | b | 7 (> 5) | 7 | 8 | "b" | 3 |

Answer: `3`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force | O(n × k) up to O(n²) | O(k) | restarts at every index; k = alphabet size |
| Sliding window with `unordered_map` | O(n) | O(k) | hashing per character, heap nodes |
| Sliding window with array (ours) | O(n) | O(1) — 128 ints | one pass, direct array lookups |

No real trade-off: the fixed array is both the fastest and the lightest. The only condition is that characters fit in 128 codes, which LeetCode's constraints guarantee.

## 10. Tricky parts
- **`"abba"`:** when we reach the last `a`, its old position (index 0) is *before* `start` (which is 2 after the second `b`). The check `lastSeen[c] > start` stops `start` from jumping backwards. Answer 2, not 3.
- **Spaces count as characters:** `" "` → 1.
- **Empty string:** the loop never runs, answer 0.

## 11. Common mistakes
- Setting `start = lastSeen[c]` without checking `> start`, which can move the window backwards (fails on `"abba"`).
- Confusing substring with subsequence (thinking `"pwke"` is valid).
- Storing `i` instead of `i + 1`, then forgetting to add 1 when moving `start`.
- Using `unordered_map` or `set`, which works but is slower and heavier.
- An array of size 26, which breaks on digits, spaces and symbols.

## 12. Pattern
**Sliding window (variable size) with a frequency/last-seen table.** Also used in:
- 424. Longest Repeating Character Replacement
- 76. Minimum Window Substring
- 438. Find All Anagrams in a String
- 567. Permutation in String
- 904. Fruit Into Baskets

## 13. Memory trick
**"Right edge walks, left edge jumps."**
Picture a sliding glass door over a row of coloured tiles. You keep pushing the right edge one tile forward. The moment a colour you can already see behind the glass shows up again, the left edge leaps straight past the old tile of that colour, using the notebook where you wrote down every tile's last spot.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need the longest continuous substring with all distinct characters. What characters can appear? Letters, digits, symbols and spaces, so ASCII."
2. **Brute force:** "From each start, extend until a repeat. That's up to O(n²) and rescans a lot."
3. **Spot the waste:** "When I hit a repeat, everything between the old copy and now is still distinct. I don't need to restart; I just need to move the left edge past the old copy."
4. **The improvement:** "Sliding window with a last-seen array of size 128. Right pointer moves every step; left pointer jumps to `lastSeen + 1` if that's inside the window. O(n) time, O(1) space."
5. **Edge cases:** "Empty string, all same characters, `abba` (the left edge must never move back), spaces."
6. **What interviewers look for:** the window invariant ("between start and i, no repeats"), the `abba` check, and choosing an array over a hash map with a reason. This is one of the most asked sliding-window questions, so being able to explain it cleanly is worth a lot.
