# 2262. Total Appeal of A String (Hard) — today's Daily Question

## 1. Problem in simple words
The **appeal** of a string is how many **different** letters it has. For example, `"abbca"` has the letters a, b, c, so its appeal is 3.

You get a string `s`. Look at **every substring** (every continuous piece of `s`), find each one's appeal, and return the **sum** of all of them.

## 2. Example
`s = "abbca"` → `28`.
- Length 1: "a","b","b","c","a" → 1+1+1+1+1 = 5
- Length 2: "ab","bb","bc","ca" → 2+1+2+2 = 7
- Length 3: "abb","bbc","bca" → 2+2+3 = 7
- Length 4: "abbc","bbca" → 3+3 = 6
- Length 5: "abbca" → 3
- Total: 5 + 7 + 7 + 6 + 3 = **28**

`s = "code"` → `20` (all letters are different, so each substring's appeal is just its length).

## 3. Brute force
For each starting point, grow the substring one letter at a time and keep track of which letters you've seen.

Steps:
- For every start `i`:
  - Clear a "seen" table of 26 letters and set `distinct = 0`.
  - For every end `j` from `i` onwards:
    - If `s[j]` is new, mark it and add 1 to `distinct`.
    - Add `distinct` to the total (that's the appeal of `s[i..j]`).

```cpp
long long total = 0;
int n = s.size();
for (int i = 0; i < n; i++) {
    bool seen[26] = {};
    int distinct = 0;
    for (int j = i; j < n; j++) {
        if (!seen[s[j] - 'a']) { seen[s[j] - 'a'] = true; distinct++; }
        total += distinct;
    }
}
return total;
```
- `long long total = 0;`: the sum can be huge (about 10¹⁰ or more), so we use a 64-bit number.
- `for (int i = 0; i < n; i++)`: choose where the substring starts.
- `bool seen[26] = {};`: one true/false box per letter, all false. `= {}` fills it with false.
- `int distinct = 0;`: number of different letters in the current substring.
- `for (int j = i; j < n; j++)`: extend the substring one letter at a time.
- `if (!seen[s[j] - 'a']) { ... distinct++; }`: `s[j] - 'a'` turns a letter into 0 to 25. If we haven't seen it yet, mark it and count it.
- `total += distinct;`: add the appeal of `s[i..j]`.
- `return total;`: the sum over all substrings.

**Why it's slow:** there are about n²/2 substrings. With `n` up to 100,000, that's about 5 billion steps, far too slow.

Analogy: to count how many different flavours appear across every possible stretch of a long ice-cream counter, you walk every stretch separately. There are billions of stretches.

## 4. Optimized logic
**Flip the question: instead of asking "how many different letters does each substring have?", ask "for each letter in `s`, in how many substrings does it count?"**

A letter appearing twice in a substring is only counted once. So we decide that each substring's letter is "counted by" its **first copy** in that substring.

When does `s[i]` count as the first copy of its letter? Let `prev` be the last index before `i` where the same letter appeared (or `-1` if none).
- The substring must **start** after `prev` and at or before `i`: that's `i - prev` choices.
- The substring must **end** at `i` or later: that's `n - i` choices.

So `s[i]` adds `(i - prev) × (n - i)` to the answer. Add this up for every `i`.

Steps:
- Keep `last[26]`, the last index each letter was seen, all starting at `-1`.
- For each `i` from left to right:
  - `c` = the letter's number (0 to 25).
  - `total += (i - last[c]) × (n - i)`.
  - Set `last[c] = i`.
- Return `total`.

Why this helps:
- **Runtime:** one pass over the string, O(n). From about 5 billion steps down to 100,000.
- **Memory:** a fixed array of 26 integers instead of a hash map. That's O(1) extra space, and a plain array is faster to read than a map, which helps on LeetCode's runtime chart.
- **No substrings are ever built:** we never copy any piece of the string.

Analogy: a school has many classrooms made from every continuous stretch of a corridor. Instead of visiting every classroom and counting different subjects, you ask each teacher: "In how many classrooms are you the first teacher of your subject?" Each teacher can answer with a quick multiplication: rooms that start after the previous teacher of the same subject, times rooms that end at or after them.

## 5. Key concepts
- **Contribution technique:** instead of summing over substrings, sum how much each position contributes. It turns an O(n²) count into O(n). Analogy: to find the total money in a class's piggy banks, ask each kid how much they put in, instead of opening every bank.
- **Counting by the first copy:** a letter repeated in a substring should count once. Choosing "the first copy counts" gives every substring exactly one counted copy per letter, so nothing is double-counted. Analogy: at a party, only the first person from each family signs the guest book.
- **Left choices × right choices:** the number of substrings containing position `i` with start in a range of size `L` and end in a range of size `R` is `L × R`. Analogy: picking a T-shirt from 3 and trousers from 4 gives 3 × 4 = 12 outfits.
- **`last[26]` as a fixed array:** only lowercase letters appear, so 26 slots are enough. Faster and smaller than `unordered_map`.
- **`long long` and the cast:** `(i - last[c]) * (n - i)` can reach about 2.5 × 10⁹ for one position, which is bigger than an `int` can hold. Casting to `long long` before multiplying prevents overflow.

## 6. Code
```cpp
class Solution {
public:
    long long appealSum(string s) {
        int last[26];                          // last index where each letter appeared
        fill(last, last + 26, -1);             // -1 = not seen yet
        int n = (int)s.size();
        long long total = 0;
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            // s[i] is the first copy of its letter in substrings that start in (last[c], i]
            // and end anywhere in [i, n-1]
            total += (long long)(i - last[c]) * (n - i);
            last[c] = i;
        }
        return total;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call the function.
- `long long appealSum(string s) {`: takes the string and returns a 64-bit total. (LeetCode's signature passes `s` by value; that copy is made by the tester's call and we keep the signature as given.)
- `int last[26];`: one slot per lowercase letter, for the last index where it appeared.
- `fill(last, last + 26, -1);`: set all 26 slots to `-1`, meaning "not seen yet". `-1` makes the formula `i - last[c]` work for a first appearance: it gives `i + 1` start choices (indexes 0 to i).
- `int n = (int)s.size();`: the string's length as a normal `int`.
- `long long total = 0;`: the running answer, 64-bit because it gets very large.
- `for (int i = 0; i < n; i++) {`: visit each position once.
- `int c = s[i] - 'a';`: turn the letter into a number from 0 ('a') to 25 ('z'). Characters are stored as numbers, so subtracting `'a'` gives the offset.
- `// s[i] is the first copy ...`: a comment explaining the formula below.
- `total += (long long)(i - last[c]) * (n - i);`: `i - last[c]` is how many starting points make `s[i]` the first copy of its letter; `n - i` is how many end points include `s[i]`. Multiply and add. `(long long)` converts before multiplying so the product can't overflow.
- `last[c] = i;`: remember that this letter was last seen here, for the next time it appears.
- `}`: end of the loop.
- `return total;`: the sum of appeals of all substrings.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`s = "abbca"`, n = 5)
| i | letter | last[letter] before | starts (i − last) | ends (n − i) | adds | total | last after |
|---|---|---|---|---|---|---|---|
| 0 | a | −1 | 1 | 5 | 5 | 5 | a=0 |
| 1 | b | −1 | 2 | 4 | 8 | 13 | b=1 |
| 2 | b | 1 | 1 | 3 | 3 | 16 | b=2 |
| 3 | c | −1 | 4 | 2 | 8 | 24 | c=3 |
| 4 | a | 0 | 4 | 1 | 4 | 28 | a=4 |

Answer: `28`, matching the hand count. Look at `i = 2`: the second `b` only counts in substrings that start exactly at index 2, because any substring starting earlier already contains the `b` at index 1.

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force | O(n²) | O(1) (26 booleans) | every substring |
| Contribution | O(n) | O(1) (26 integers) | one pass, fixed array |

No trade-off: the contribution version is better on both time and memory.

## 10. Tricky parts
- **Avoiding double counting:** only the *first* copy of a letter in each substring counts. That's why starts are limited to after the previous same letter.
- **Starting `last` at −1:** makes the first appearance get `i + 1` starts without a special case.
- **Overflow:** both the product and the total need `long long`. For n = 10⁵, the total can be around 10¹⁰ or more.

## 11. Common mistakes
- Multiplying two `int`s and only then storing in `long long`. The overflow already happened. Cast first.
- Using `i - last[c] + 1`. The previous copy's own index is not a valid start, so the count is `i - last[c]`.
- Using `n - i - 1` for ends: the substring can end at `i` itself, so it's `n - i`.
- Building substrings with `substr()`: O(n²) copies and Time Limit Exceeded.
- Using an `unordered_map` for `last`: correct, but slower and heavier than a 26-slot array.

## 12. Pattern
**Contribution counting over all substrings/subarrays: count how many substrings each position "belongs to" and multiply left choices by right choices.**

Other problems that use it:
- 828. Count Unique Characters of All Substrings of a Given String (close cousin: uses previous *and* next occurrence)
- 907. Sum of Subarray Minimums
- 2104. Sum of Subarray Ranges (Day 1)
- 2063. Vowels of All Substrings (the simplest version: `(i + 1) * (n - i)`)

## 13. Memory trick
**"Gap behind × road ahead."**

Picture each letter as a lamp post on a road. A lamp post lights up every stretch of road that starts in the gap since the last lamp of the same colour (the gap behind) and ends anywhere further along (the road ahead). Multiply the gap by the road, and that's how many stretches it lights.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Appeal = number of distinct characters. Sum the appeal over all substrings. Only lowercase letters, length up to 10⁵, so the answer needs 64 bits."
2. **Brute force:** "For each start, extend the end and keep a seen-array: O(n²) total. At 10⁵ that's about 5 × 10⁹ operations, too slow."
3. **Spot the waste:** "I'm recounting the same letters in overlapping substrings. Instead, I can ask how many substrings each character contributes to."
4. **The improvement:** "A letter counts once per substring, so I credit it to its first copy. `s[i]` is the first copy when the start is after the previous same letter and the end is at or after i. That's `(i - prev) * (n - i)` substrings. Sum over i with a 26-slot last-seen array: O(n) time, O(1) space."
5. **Edge cases:** "One character: answer 1. All the same letter like 'aaaa': each new copy only gets starts at itself, total = n(n+1)/2 = 10. All different letters: each substring's appeal is its length. Cast to long long before multiplying."
6. **What interviewers look for:** the shift from "sum over substrings" to "sum over each character's contribution", and a clear rule that prevents double counting. Mentioning the related problem 828 (unique characters, which needs the next occurrence too) shows you see the general pattern.
