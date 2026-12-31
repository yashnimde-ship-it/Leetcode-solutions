# 14. Longest Common Prefix (Easy)

## 1. Problem in simple words
You get a list of words. Find the longest piece of text that **every** word starts with (the "common prefix"). If they don't share even the first letter, return an empty string `""`.

There are up to 200 words, each up to 200 lowercase letters long, and a word can be empty.

## 2. Example
- `strs = ["flower", "flow", "flight"]` → `"fl"`. All three start with `f`, then `l`. At the third letter, `flower` and `flow` have `o` but `flight` has `i`, so we stop.
- `strs = ["dog", "racecar", "car"]` → `""`. The first letters `d`, `r`, `c` already differ.
- `strs = ["ab", "a"]` → `"a"`. The second word runs out after one letter.

```
f l o w e r
f l o w
f l i g h t
^ ^ x        → stop at column 2, answer "fl"
```

## 3. Brute force
A first idea: try every possible prefix of the first word, from longest to shortest, and check whether every word starts with it.

Steps:
- For `len` from the first word's length down to 0:
  - Cut `prefix = first.substr(0, len)`.
  - Check every word: does it start with `prefix`?
  - If all do, return `prefix`.

```cpp
string longestCommonPrefix(vector<string>& strs) {
    for (int len = strs[0].size(); len >= 0; --len) {
        string prefix = strs[0].substr(0, len);
        bool ok = true;
        for (const string& w : strs)
            if (w.compare(0, len, prefix) != 0) ok = false;
        if (ok) return prefix;
    }
    return "";
}
```
- `string longestCommonPrefix(vector<string>& strs) {`: the function; it returns the answer as a `string`.
- `for (int len = strs[0].size(); len >= 0; --len) {`: try prefix lengths from the full first word down to 0.
- `string prefix = strs[0].substr(0, len);`: make a new string holding the first `len` letters. This copies letters every time.
- `bool ok = true;`: assume this prefix works until a word proves otherwise.
- `for (const string& w : strs)`: look at every word. `const string&` means "read it without copying".
- `if (w.compare(0, len, prefix) != 0) ok = false;`: compare the first `len` letters of `w` with `prefix`; if they differ (or `w` is too short), this prefix fails.
- `if (ok) return prefix;`: every word matched, so this is the longest shared prefix.
- `}`: end of the length loop.
- `return "";`: never really reached (length 0 always works), but the compiler likes a return.
- `}`: end of the function.

**Why it's slow:** for every length it re-checks every word from the beginning, and it copies a new prefix string each time. With `m` letters in the first word and `n` words, that is about `n × m × m` letter checks.

Analogy: to find how far a group of friends walked together on the same road, you ask "did everyone walk 200 metres together? 199? 198?..." and each time everyone retraces the whole route from the start.

## 4. Optimized logic: read column by column
Line the words up like rows in a table and read **down** each column, left to right. The first column where a word ends or a letter differs is where the shared part stops.

Steps:
- Keep a reference `first` to the first word (the prefix can never be longer than it).
- For each position `i` in `first`:
  - Remember the letter `c = first[i]`.
  - For every other word `j`: if word `j` has no letter at `i` (it's too short) or its letter isn't `c`, return `first.substr(0, i)`.
- If the loop finishes, the whole first word is shared, so return `first`.

Why this helps:
- **Runtime:** each letter is looked at at most once, and we stop at the very first mismatch. Worst case is the total number of letters, O(S). In the `"dog","racecar","car"` case we stop after looking at just 2 letters.
- **Memory:** we only build one string, the answer, at the very end. `const string& first` is a reference, so no copy of the first word.
- **No sorting:** a known trick is to sort the words and compare only the first and last, but sorting costs O(S log n) and moves strings around. Column scanning is faster and uses no extra memory.

Analogy: a teacher checks a pile of answer sheets question by question. For question 1 they run a finger down everyone's answer; if they all match, they move to question 2. The moment one student wrote something different, they stop: that's how far the whole class agreed.

## 5. Key concepts
- **Prefix:** the start of a word. `"fl"` is a prefix of `"flower"`. Why it matters: a common prefix must match from the very first letter with no gaps. Analogy: the area code at the start of phone numbers.
- **Vertical scanning:** comparing the i-th letter of all words before moving to letter i+1. Why it helps here: we stop at the first column that fails, so we never look at letters past the answer. Analogy: reading down one column of a spreadsheet.
- **Early return:** leaving the function the moment the answer is known. Why it helps: no wasted work after the first mismatch. Analogy: leaving a shop as soon as you find what you came for.
- **References (`const string&`):** a second name for an existing string, with no copy made. `const` means we promise not to change it. Why it helps: copying a 200-letter word costs time and memory. Analogy: pointing at a book on the shelf instead of photocopying it.
- **`substr(0, i)`:** makes a new string with the first `i` letters. We call it only once, at the end. Analogy: cutting a ribbon at the right spot.
- **Bounds check before reading:** `i == strs[j].size()` is checked before `strs[j][i]`, because reading past the end of a string is a bug. Analogy: checking a seat exists before sitting on it.

## 6. Code
```cpp
class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        const string& first = strs[0];                 // the prefix can't be longer than any word
        for (int i = 0; i < (int)first.size(); ++i) {  // check column i of every word
            char c = first[i];
            for (int j = 1; j < (int)strs.size(); ++j)
                if (i == (int)strs[j].size() || strs[j][i] != c)
                    return first.substr(0, i);         // word j ran out or differs: stop here
        }
        return first;                                  // the whole first word is shared
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects your answer in.
- `public:`: everything below can be called from outside the class (LeetCode's tester calls it).
- `string longestCommonPrefix(vector<string>& strs) {`: takes the list of words by reference (`&`, so the list isn't copied) and returns the answer string.
- `const string& first = strs[0];                 // the prefix can't be longer than any word`: `first` is another name for the first word, not a copy. The problem promises at least one word, so `strs[0]` exists.
- `for (int i = 0; i < (int)first.size(); ++i) {  // check column i of every word`: walk through the positions of the first word. `first.size()` is an unsigned number; `(int)` turns it into a normal `int` so comparing with `i` gives no warning.
- `char c = first[i];`: the letter every word must have at position `i`.
- `for (int j = 1; j < (int)strs.size(); ++j)`: look at every other word. We start at 1 because word 0 is `first` itself.
- `if (i == (int)strs[j].size() || strs[j][i] != c)`: two ways to fail. First, word `j` has exactly `i` letters, so it has no letter at position `i`. Second, its letter differs. `||` checks the left side first, so we never read past the end.
- `return first.substr(0, i);         // word j ran out or differs: stop here`: positions `0` to `i-1` matched for everyone, so the answer is the first `i` letters.
- `}`: end of the column loop.
- `return first;                                  // the whole first word is shared`: every column matched, so the whole first word is the prefix. This returns a copy of it.
- `}`: end of the function.
- `};`: end of the class. The semicolon is required after a class in C++.

## 8. Dry run (`["flower", "flow", "flight"]`)
| i | c | "flow"[i] | "flight"[i] | Result |
|---|---|---|---|---|
| 0 | f | f | f | all match, go on |
| 1 | l | l | l | all match, go on |
| 2 | o | o | i | mismatch at "flight" → return `first.substr(0, 2)` |

Answer: `"fl"`. We looked at only 8 letters in total.

`["ab", "a"]`: at `i = 1`, word `"a"` has size 1, so `i == size` and we return `"a"` without ever reading past its end.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (try every length) | O(n × m²) | O(m) | re-checks all words and copies a prefix for each length |
| Sort, then compare first and last | O(S log n) | O(1) to O(S) | sorting compares whole strings |
| Column scan (ours) | O(S) | O(1) besides the answer | each letter looked at at most once, stops early |

`n` = number of words, `m` = length of the first word, `S` = total letters in all words. The answer string itself is the only memory we create, and the problem needs us to return it.

## 10. Tricky parts
- **A word shorter than the first one.** Check the length before reading `strs[j][i]`.
- **An empty word** like `""` in the list: at `i = 0` its size is 0, so we return `""` at once.
- **Only one word:** the inner loop never runs and we return the whole word.
- **Order of the `||` check:** the size check must come first. If you write `strs[j][i] != c || i == size`, you read a letter that isn't there.

## 11. Common mistakes
- Comparing only the first two words. The third word can cut the prefix shorter.
- Returning `first.substr(0, i + 1)`: off by one. Position `i` is the one that failed, so it must not be included.
- Building the prefix letter by letter with `+=` inside the loop. It works, but it does extra copying; cutting once at the end is cleaner.
- Forgetting the `(int)` cast and getting a "signed vs unsigned" warning.

## 12. Pattern
**Vertical scanning / compare several sequences position by position, stop at the first difference.**

Other problems that use the same idea:
- 1858. Longest Word With All Prefixes (prefixes again, with a trie)
- 208. Implement Trie (Prefix Tree): the data structure built for prefix questions
- 2416. Sum of Prefix Scores of Strings
- 3043. Find the Length of the Longest Common Prefix

## 13. Memory trick
**"Read down the columns, stop at the first odd one out."**

Picture the words written one under another on a whiteboard. You slide a ruler down over one column at a time. The moment a column has a different letter or a gap, you draw a red line there. Everything left of the red line is the answer.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need the longest string that every word starts with. If there's no shared start I return an empty string. Can the list be empty, or can words be empty?" (Here the list has at least one word; words can be empty.)
2. **Brute force first:** "I could try every prefix length of the first word from longest to shortest and check all words. That's about n × m² letter checks."
3. **Spot the waste:** "If the first 3 letters match everywhere, I don't need to check them again for length 4. I can grow the prefix one column at a time and stop at the first mismatch."
4. **The improvement:** "Scan column by column using the first word as the guide. For each position, check every word; if one is too short or differs, return the prefix so far. That's O(S) time and O(1) extra space."
5. **Mention the alternatives:** "Sorting and comparing only the first and last word also works, in O(S log n). A trie works if there are many queries. For one query, column scanning is simplest and fastest."
6. **Edge cases:** one word, an empty word, words where one is a prefix of another (`"ab"`, `"a"`), no shared first letter.
7. **What interviewers look for:** a bounds check before indexing, a correct stop position (no off-by-one), avoiding needless string copies, and a clear explanation of why stopping early is safe.
