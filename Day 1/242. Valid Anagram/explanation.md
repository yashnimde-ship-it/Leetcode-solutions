# 242. Valid Anagram (Easy)

## 1. Problem in simple words
You get two words, `s` and `t`. Return `true` if `t` uses **exactly the same letters, the same number of times**, as `s`, just in a different order. That's called an anagram. Otherwise return `false`. Both words contain only lowercase English letters.

## 2. Example
- `s = "anagram"`, `t = "nagaram"` → `true`. Both have three a's, one n, one g, one r, one m.
- `s = "rat"`, `t = "car"` → `false`. `s` has a "t" but `t` has a "c".

## 3. Brute force
Idea: sort both words alphabetically. If they're anagrams, the sorted versions will be identical.

Steps:
- Sort the letters of `s`.
- Sort the letters of `t`.
- Compare the two sorted words.

```cpp
sort(s.begin(), s.end());
sort(t.begin(), t.end());
return s == t;
```
- `sort(s.begin(), s.end());`: rearranges the letters of `s` in alphabetical order, e.g. "anagram" becomes "aaagmnr".
- `sort(t.begin(), t.end());`: does the same for `t`, e.g. "nagaram" becomes "aaagmnr".
- `return s == t;`: if the sorted words match letter for letter, they're anagrams.

This is actually a decent answer, but sorting takes O(n log n) time. A truly naive brute force (for each letter of `s`, search `t` for a matching unused letter and cross it out) is O(n²).

**Why it's slower than needed:** sorting does more work than we need. We don't care about the order of letters at all, only how many of each there are.

Analogy: to check whether two bags have the same coins, you don't need to line the coins up from smallest to largest. You just count how many ₹1, ₹2, ₹5 and ₹10 coins each bag has.

## 4. Optimized logic
Count letters instead of sorting.
- If the lengths differ, they can't be anagrams, so return `false` immediately.
- Make 26 counters, one for each letter a to z, all starting at 0.
- Walk through both words together. For each position, add 1 for the letter in `s` and subtract 1 for the letter in `t`.
- At the end, if every counter is back to 0, every letter was balanced, so it's an anagram.

Analogy: a weighing scale. Every letter of `s` goes on the left pan, every letter of `t` on the right pan, sorted into 26 little trays. If every tray balances perfectly, the words are anagrams.

## 5. Key concepts
- **Frequency counting:** instead of remembering where things are, remember how many of each there are. It helps because anagrams are defined only by counts, not order. Analogy: a shopkeeper's stock register says "12 pens, 5 notebooks", not where each pen sits on the shelf.
- **Fixed-size array as a hash map:** with only 26 possible letters, an `int count[26]` works like a tiny, super-fast hash map. `s[i] - 'a'` turns a letter into an index: 'a' → 0, 'b' → 1, ..., 'z' → 25. It helps because array access is the fastest lookup there is.
- **Character arithmetic:** in C++ a `char` is stored as a number (its ASCII code), so `'c' - 'a'` equals 2. Analogy: seat numbers in a row. If row seats start at 'a', then seat 'c' is 2 seats from the start.
- **Pass by `const` reference (`const string&`):** LeetCode's starter code takes the strings by value, which copies both of them (up to 50,000 letters each) before we even start. Taking them as `const string&` reads the originals directly, and `const` promises we won't change them. It helps both runtime and memory. Analogy: reading a notice on the college board instead of photocopying it first.
- **Increment / decrement trick:** using +1 for one word and −1 for the other means we only need one array and one final check.
- **Early length check:** different lengths can never be anagrams, so we skip all the work.

## 6. Code
```cpp
class Solution {
public:
    bool isAnagram(const string& s, const string& t) {
        if (s.size() != t.size()) {         // different lengths can't match
            return false;
        }
        int count[26] = {0};                // one counter per letter a-z
        for (size_t i = 0; i < s.size(); i++) {
            count[s[i] - 'a']++;            // letter from s: add one
            count[t[i] - 'a']--;            // letter from t: take one away
        }
        for (int c : count) {
            if (c != 0) {                   // some letter didn't balance out
                return false;
            }
        }
        return true;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer in a class called `Solution`.
- `public:`: makes the function usable from outside the class, so LeetCode can call it.
- `bool isAnagram(const string& s, const string& t) {`: takes the two words by `const` reference, so neither is copied and neither can be changed, and returns true or false.
- `if (s.size() != t.size()) {`: compares the lengths of the two words.
- `return false;`: different lengths mean different letter counts, so it can't be an anagram.
- `}`: closes the `if`.
- `int count[26] = {0};`: makes an array of 26 integers, all set to 0. `count[0]` is for 'a', `count[25]` is for 'z'.
- `for (size_t i = 0; i < s.size(); i++) {`: walks through every position. Both words have the same length now, so one loop covers both. `size_t` matches the type `size()` returns, so there's no signed/unsigned warning and no cast needed.
- `count[s[i] - 'a']++;`: finds the counter for the letter at position `i` in `s` and adds 1.
- `count[t[i] - 'a']--;`: finds the counter for the letter at position `i` in `t` and subtracts 1.
- `}`: closes the loop.
- `for (int c : count) {`: goes through all 26 counters one by one.
- `if (c != 0) {`: a counter that isn't zero means one word had more of that letter than the other.
- `return false;`: so it's not an anagram.
- `}`: closes the `if`.
- `}`: closes the loop.
- `return true;`: every counter was 0, so the letters match exactly.
- `}`: closes the function.
- `};`: closes the class.

## 8. Dry run (`s = "rat"`, `t = "car"`)
Lengths are both 3, so we continue. Only non-zero counters are shown.

| i | s[i] | t[i] | Counters after |
|---|------|------|----------------|
| 0 | r | c | r:+1, c:−1 |
| 1 | a | a | r:+1, c:−1 (a: +1 −1 = 0) |
| 2 | t | r | t:+1, c:−1 (r: +1 −1 = 0) |

Final check: `c` is −1 and `t` is +1, not zero, so return `false`. Correct, since "rat" has a t and "car" has a c.

## 9. Time and space complexity
| Approach | Time | Extra space |
|----------|------|-------------|
| Cross-out brute force | O(n²) | O(n) |
| Sort both | O(n log n) | O(1) to O(n), depending on the sort |
| Count array (our code) | O(n) | O(1), since 26 counters is a fixed size |

## 10. Tricky parts
- **Length check first.** Without it, the single loop would read past the end of the shorter word.
- **Why O(1) space?** The array is always 26 items, whether the words have 5 letters or 50,000. Fixed size means constant space.
- **Follow-up: Unicode letters.** If words can contain any character (Hindi, emoji), a 26-slot array isn't enough. Use `unordered_map<char, int>` (or `unordered_map<char32_t, int>`) instead.

## 11. Common mistakes
- Writing `count[s[i]]` instead of `count[s[i] - 'a']`, which uses the ASCII code (like 97) as the index and goes out of bounds.
- Forgetting the length check.
- Declaring `int count[26];` without `= {0}`, which leaves random garbage in the counters.
- Returning `true` inside the final loop too early, before all 26 counters are checked.

## 12. Pattern
**Frequency counting.** Whenever order doesn't matter and only "how many of each" does, count instead of sort. With a small fixed alphabet, use an array; otherwise use a hash map.

Related problems: 49. Group Anagrams (uses the same idea as a key), 383. Ransom Note, 387. First Unique Character in a String, 438. Find All Anagrams in a String, 567. Permutation in String.

## 13. Memory trick
**"Two pans, 26 trays: everything must balance."**

Picture an old-fashioned weighing scale at a kirana shop, but with 26 tiny trays labelled a to z on each side. Drop every letter of `s` into the left trays and every letter of `t` into the right trays. If even one tray tips, it's not an anagram. Plus one for left, minus one for right, and every tray must end at zero.

## 14. Interview takeaway
How to talk through it out loud:
- **Restate and confirm:** "An anagram means same letters with the same counts. Are the inputs only lowercase a to z?" This question matters, because it decides array vs hash map.
- **Give the brute force:** "I could sort both strings and compare. That's O(n log n) time."
- **Spot the waste:** "Sorting puts letters in order, but order doesn't matter here. Only counts matter."
- **Give the improvement:** "I'll count letters with a 26-slot array: +1 for s, −1 for t, then check all zeros. That's O(n) time and O(1) space."
- **Edge cases:** different lengths, empty strings (two empty strings are anagrams), and repeated letters like "aab" vs "abb".
- **Follow-up ready:** "For Unicode, I'd switch the array to an unordered_map."
- **What interviewers look for:** asking about the character set before coding, and explaining why the count array counts as O(1) space. Those two details show real understanding.
