# 383. Ransom Note (Easy)

## 1. Problem in simple words
You have two strings of lowercase letters: `ransomNote` and `magazine`. Can you build `ransomNote` by cutting letters out of `magazine`? Each letter in the magazine can be used **only once**. Return `true` if you can, `false` if you can't.

## 2. Example
- `ransomNote = "a"`, `magazine = "b"` → `false` (no `a` in the magazine).
- `ransomNote = "aa"`, `magazine = "ab"` → `false` (only one `a`).
- `ransomNote = "aa"`, `magazine = "aab"` → `true` (two `a`s are there).

## 3. Brute force
For each letter of the note, search the magazine for an unused copy of it. When you find one, mark it as used so it can't be used again.

Steps:
- Make a list `used` with one `false` per magazine letter.
- For each letter `c` of the note:
  - Walk through the magazine and find the first position with letter `c` that isn't used yet.
  - If there is none, return `false`. Otherwise mark it used.
- If every note letter found a match, return `true`.

```cpp
vector<bool> used(magazine.size(), false);
for (char c : ransomNote) {
    bool found = false;
    for (int i = 0; i < (int)magazine.size(); i++) {
        if (!used[i] && magazine[i] == c) { used[i] = true; found = true; break; }
    }
    if (!found) return false;
}
return true;
```
- `vector<bool> used(magazine.size(), false);`: one flag per magazine letter; `false` means "not cut out yet".
- `for (char c : ransomNote) {`: take each letter of the note in turn.
- `bool found = false;`: we haven't found this letter yet.
- `for (int i = 0; i < (int)magazine.size(); i++) {`: scan the magazine from the start.
- `if (!used[i] && magazine[i] == c) { used[i] = true; found = true; break; }`: a free copy of `c`: cut it out (mark used), remember we found it, and stop scanning.
- `}`: end of the scan.
- `if (!found) return false;`: no free copy anywhere, so the note can't be built.
- `}`: end of the loop over the note.
- `return true;`: every letter was found.

**Why it's slow:** for each of the note's `r` letters we may scan all `m` magazine letters, so it's O(r × m). With both up to 100,000 letters, that's up to 10 billion steps.

Analogy: for every letter you need, you flip through the whole magazine page by page from the start, looking for that letter. You do this again and again, even though you could have counted all the letters once.

## 4. Optimized logic
We don't care **where** the letters are, only **how many** of each letter the magazine has. So count them once. There are only 26 lowercase letters, so a tiny array of 26 counters is enough.

Steps:
- Quick check: if the note is longer than the magazine, there can't be enough letters. Return `false`.
- Make `count[26]`, all zeros.
- For each magazine letter, add 1 to its counter. Now `count` is our stock of letters.
- For each note letter, take 1 from its counter. If a counter goes below 0, we just used a letter we don't have. Return `false` straight away.
- If we get through the whole note, return `true`.

Why this helps:
- **Runtime:** one pass over the magazine and one over the note, O(m + r). Each step is a simple array index, which is very fast.
- **Memory:** 26 integers on the stack, O(1) extra space. No hash map, no allocation.
- **A fixed array instead of `unordered_map`:** a hash map must hash each letter and allocate nodes. An array of 26 just uses `c - 'a'` as the index, which is much faster and smaller. This is what pushes the solution to the fast end of LeetCode's runtime and memory charts.
- **Taking the strings by `const string&`:** LeetCode's template passes them by value (a copy). Using a reference avoids copying up to 100,000 characters twice. `const` promises we won't change them.
- **Early return when a counter goes negative:** we stop at the first missing letter instead of finishing the loop.
- **The length check first:** a cheap test that skips all the work in an obvious "no" case.

Analogy: a shopkeeper counts the stock once: 5 a's, 2 b's... Then for each item on the order list, they take one from the stock. The moment some shelf is empty, they say "can't fill this order".

## 5. Key concepts
- **Counting instead of searching:** when only the number of each thing matters, count once and then look up the count. Analogy: instead of searching your wardrobe each morning for socks, you know you have 4 pairs left.
- **Fixed-size array as a counter (`int count[26]`):** for a small, known set of keys (26 letters), an array is the fastest "map". Slot 0 is `a`, slot 1 is `b`, and so on. Analogy: a pigeonhole cabinet with 26 labelled boxes.
- **`c - 'a'`:** letters are stored as numbers. `'a'` is 97, `'b'` is 98, ... So `c - 'a'` turns `'a'` into 0, `'b'` into 1, ..., `'z'` into 25: exactly the box number.
- **`int count[26] = {};`:** the `= {}` sets all 26 boxes to 0. Without it they'd hold garbage values.
- **Pre-decrement `--count[x]`:** subtracts 1 first, then gives the new value. So `--count[c - 'a'] < 0` means "use one, and check if we went below zero" in one go.
- **`const string&`:** a reference (`&`) means no copy is made; `const` means read-only. Good for big inputs you only read.

## 6. Code
```cpp
class Solution {
public:
    bool canConstruct(const string& ransomNote, const string& magazine) {
        if (ransomNote.size() > magazine.size()) return false;   // not enough letters at all
        int count[26] = {};                                      // one box per letter a..z
        for (char c : magazine) count[c - 'a']++;                // stock the letters we have
        for (char c : ransomNote)
            if (--count[c - 'a'] < 0) return false;              // used a letter we don't have
        return true;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects. It makes an object and calls our function.
- `public:`: makes the function callable from outside the class.
- `bool canConstruct(const string& ransomNote, const string& magazine) {`: returns `true` or `false`. Both strings are taken by `const` reference: no copies, read-only. (LeetCode's template uses `string` by value; a `const string&` works the same and saves memory.)
- `if (ransomNote.size() > magazine.size()) return false;   // not enough letters at all`: if the note needs more letters than the magazine has in total, it's impossible. Return early.
- `int count[26] = {};                                      // one box per letter a..z`: 26 counters, all starting at 0.
- `for (char c : magazine) count[c - 'a']++;                // stock the letters we have`: for each magazine letter, add 1 to its box. `c - 'a'` picks the box.
- `for (char c : ransomNote)`: for each letter the note needs.
- `if (--count[c - 'a'] < 0) return false;              // used a letter we don't have`: take one from that letter's box. If the box is now below 0, the magazine didn't have enough of this letter.
- `return true;`: every note letter was available.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`ransomNote = "aa"`, `magazine = "aab"`)
Length check: 2 ≤ 3, go on.

After counting the magazine: `count[a] = 2`, `count[b] = 1`, others 0.

| Note letter | Box before | Box after | Below 0? |
|---|---|---|---|
| a | 2 | 1 | no |
| a | 1 | 0 | no |

End of note, return `true`.

With `magazine = "ab"`: `count[a] = 1`. First `a` → 0, second `a` → -1, below 0, return `false`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (search + mark) | O(r × m) | O(m) | each note letter may scan the whole magazine; one flag per magazine letter |
| Optimized (26 counters) | O(r + m) | O(1) | one pass each; 26 integers no matter the input size |

No trade-off: the counting version wins on both. (`r` = note length, `m` = magazine length.)

## 10. Tricky parts
- **Each magazine letter counts once:** that's why we subtract from the count, not just check that the letter exists.
- **Only lowercase letters:** the problem promises this, which is what lets us use 26 boxes. For any characters, you'd need 128 or 256 boxes.
- **The order of letters doesn't matter:** "ab" can make "ba". Counting ignores order, which is exactly right here.

## 11. Common mistakes
- Checking only whether each letter **appears** in the magazine (`magazine.find(c)`), forgetting that letters can be used once. "aa" from "ab" would wrongly return `true`.
- Counting the note instead of the magazine and then comparing the wrong way round.
- Using `unordered_map<char, int>`: correct, but slower and heavier than a 26-box array.
- Forgetting `= {}`, so the counters start with random values.

## 12. Pattern
**Frequency counting with a fixed array.** Same idea as Day 1's 242. Valid Anagram.

Other problems that use it:
- 242. Valid Anagram
- 387. First Unique Character in a String
- 1189. Maximum Number of Balloons
- 438. Find All Anagrams in a String (counting plus a sliding window)
- 49. Group Anagrams (letter counts as a key)

## 13. Memory trick
**"Count the shop, then shop."**

Picture a tiny stationery shop with 26 drawers, one per letter. First you count what's in each drawer. Then you walk down your shopping list and take one letter from its drawer each time. The moment you open an empty drawer, you know the order can't be filled.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need to check whether the magazine has at least as many of each letter as the note needs. Each magazine letter is used once. Only lowercase English letters?" (Yes.)
2. **Brute force:** "For each note letter, search the magazine for an unused copy and mark it. That's O(r × m)."
3. **Spot the waste:** "I keep searching the magazine again and again, but I only care how many of each letter there are, not where they are."
4. **The improvement:** "Count magazine letters once in a 26-slot array, then subtract for each note letter. If any count goes negative, return false. O(r + m) time, O(1) extra space."
5. **Edge cases:** "Note longer than magazine: return false immediately. Same letters in different order: still true. A letter missing entirely: its count goes from 0 to -1."
6. **What interviewers look for:** that you pick an array over a hash map when the keys are small and known, and can say why (no hashing, no allocation); that you return early; and that you can extend it: "For Unicode input, I'd switch to an `unordered_map`, or a 256-slot array for plain bytes."
