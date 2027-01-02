# 1796. Second Largest Digit in a String (Easy) · Daily Question, 2027-01-02

## 1. Problem in simple words
You get a string `s` made of lowercase English letters and digits. Look only at the digits. Return the **second largest different digit** in it, or `-1` if there isn't one.

"Different" matters: in `"abc1111"` the only digit is 1, repeated, so there is no second largest and the answer is `-1`. The string is 1 to 500 characters long.

## 2. Example
```
s = "dfa12321afd"  → 2    (digits present: 1, 2, 3; largest 3, second largest 2)
s = "abc1111"      → -1   (only the digit 1)
s = "abc"          → -1   (no digits at all)
s = "a9b8"         → 8
s = "0a0b1"        → 0    (digits 0 and 1; 0 is a real answer, not "none")
```

## 3. Brute force
A first idea: put every digit into a `set` (which keeps only different values, in sorted order), then read the second one from the end.

Steps:
- For each character, if it's a digit, insert its value into a set.
- If the set has fewer than 2 values, return -1.
- Otherwise return the second largest value in the set.

```cpp
int secondHighest(string s) {
    set<int> ds;
    for (char c : s)
        if (isdigit(c)) ds.insert(c - '0');
    if (ds.size() < 2) return -1;
    return *next(ds.rbegin());
}
```
- `int secondHighest(string s) {`: takes the string **by value**, which makes a full copy of it.
- `set<int> ds;`: a set of digits; it drops repeats and keeps values sorted.
- `for (char c : s)`: look at every character, one at a time.
- `if (isdigit(c)) ds.insert(c - '0');`: `isdigit` checks for '0'…'9'; `c - '0'` turns the character into its number (see Key concepts), and `insert` adds it (a repeat is ignored).
- `if (ds.size() < 2) return -1;`: fewer than two different digits means no second largest.
- `return *next(ds.rbegin());`: `rbegin()` points at the largest value; `next(...)` moves one step toward smaller values; `*` reads the value there.
- `}`: end of the function.

**Why it's wasteful:** it's O(n) and correct, but a `set` is a tree: every insert allocates a node on the heap and does comparisons to keep it sorted. We store up to 10 values when we only ever need the top two. Taking the string by value also copies up to 500 characters for nothing.

Analogy: to find the two tallest people in a room, you line everyone up in height order with name tags. You only needed to keep an eye on the tallest two as people walked in.

## 4. Optimized logic
Keep just two numbers while you scan: `first` (the largest digit so far) and `second` (the largest digit **smaller than** `first`). Both start at `-1`, meaning "none yet".

For each digit `d`:
- **`d > first`:** a new champion. The old champion drops to second place: `second = first`, then `first = d`.
- **`first > d > second`:** not the champion, but better than the runner-up: `second = d`.
- **`d == first`, or `d <= second`:** changes nothing. This is how repeats are ignored.

At the end, `second` is the answer; it's still `-1` if there was never a second different digit.

Why this is better:
- **Runtime:** one pass and a few integer comparisons per character; no heap allocation, no tree balancing.
- **Memory:** O(1): two `int`s. We take the string as `const string&` so it isn't copied. (LeetCode's own signature takes `string s`; changing it to a `const` reference is allowed and saves the copy.)

Analogy: a race with a gold and a silver medal. Each new runner who beats the gold winner takes gold, and the old gold winner gets silver. A runner who is between gold and silver takes silver. A runner who ties the gold winner changes nothing.

## 5. Key concepts
- **Tracking the top two in one pass:** keep `first` and `second` and update them as you go. *Why it helps here:* we need only two values, not all of them, so no container is needed. *Analogy:* a scoreboard that shows only 1st and 2nd place.
- **Order of updates matters:** in the "new largest" case, move `first` into `second` **before** overwriting `first`. *Why it helps here:* otherwise the old largest value is lost. *Analogy:* move the old champion to the silver step before the new one climbs onto gold.
- **Strict `<` to skip repeats:** `d < first` in the second condition. *Why it helps here:* the second largest must be **different** from the largest, so a repeat of `first` must not become `second`. *Analogy:* a photo finish tie doesn't give the same runner both medals.
- **`c - '0'`:** characters are stored as numbers (ASCII codes), and '0' to '9' come one after another, so `'7' - '0'` is 7. *Why it helps here:* it turns a digit character into its value with one subtraction. *Analogy:* house numbers on a street that start at '0'; subtract the first house's number to get how far along you are.
- **Sentinel `-1`:** a value that can never be a real digit, meaning "nothing yet". *Why it helps here:* any real digit (0 to 9) beats it, and it's exactly what we must return when there's no answer. *Analogy:* an empty trophy shelf with a "no winner yet" card.
- **`const string&`:** pass by reference (`&`, no copy) and `const` (we promise not to change it). *Why it helps here:* avoids copying up to 500 characters. *Analogy:* reading a library book in the library instead of photocopying it first.

## 6. Code
```cpp
class Solution {
public:
    int secondHighest(const string& s) {
        int first = -1, second = -1;                  // largest and second largest digit so far
        for (char c : s) {
            if (c < '0' || c > '9') continue;         // letters don't count
            int d = c - '0';                          // turn '7' into 7
            if (d > first) {                          // new largest: old largest drops to second
                second = first;
                first = d;
            } else if (d < first && d > second) {     // strictly between them: new second
                second = d;
            }
        }
        return second;                                // still -1 if there was no second digit
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode expects a class named `Solution`.
- `public:`: makes the function callable by LeetCode's test code.
- `int secondHighest(const string& s) {`: returns the answer digit, or -1. `const string&` reads the caller's string directly without copying it, and promises not to change it.
- `int first = -1, second = -1;                  // largest and second largest digit so far`: both start at -1, meaning "not found yet". Any digit 0–9 is bigger.
- `for (char c : s) {`: a range-based `for` loop: `c` takes each character of `s` in turn.
- `if (c < '0' || c > '9') continue;         // letters don't count`: if the character is outside '0'…'9', it's a letter; `continue` jumps straight to the next character. (This compare is what `isdigit` does, without the function call.)
- `int d = c - '0';                          // turn '7' into 7`: the digit's number value.
- `if (d > first) {                          // new largest: old largest drops to second`: this digit beats the current largest.
- `second = first;`: the old largest becomes the second largest. This must happen **before** the next line.
- `first = d;`: the new largest.
- `} else if (d < first && d > second) {     // strictly between them: new second`: not a new largest, but strictly smaller than `first` (so not a repeat of it) and bigger than the current `second`.
- `second = d;`: the new second largest.
- `}`: end of the `if` / `else if`. A digit that equals `first`, or isn't bigger than `second`, falls through and changes nothing.
- `}`: end of the loop.
- `return second;                                // still -1 if there was no second digit`: the answer.
- `}`: end of the function.
- `};`: end of the class; the `;` is required.

## 8. Dry run
`s = "dfa12321afd"`

| char | digit? | d | rule | first | second |
|---|---|---|---|---|---|
| d, f, a | no | | skip | -1 | -1 |
| 1 | yes | 1 | 1 > -1: new largest | 1 | -1 |
| 2 | yes | 2 | 2 > 1: new largest | 2 | 1 |
| 3 | yes | 3 | 3 > 2: new largest | 3 | 2 |
| 2 | yes | 2 | 2 < 3 but not > 2 | 3 | 2 |
| 1 | yes | 1 | 1 < 3 but not > 2 | 3 | 2 |
| a, f, d | no | | skip | 3 | 2 |

Answer: `second = 2`. For `"abc1111"`: the first 1 sets `first = 1`; each later 1 equals `first`, so nothing changes, and `second` stays -1.

## 9. Complexity
- **Brute force:** time O(n), because the set never holds more than 10 digits, so each insert is cheap; space O(n) for the copied string, plus up to 10 set nodes, each a separate heap allocation.
- **Optimized:** time O(n), one pass; space O(1), two integers and no copy of the string.
- **Trade-off:** none; the two-variable version wins on both. Another valid O(1) way is a `bool seen[10]` array, then scan from 9 down to find the second `true`; it's also fine, just two loops instead of one.

## 10. Tricky parts
- **Repeats don't count.** `"1111"` gives -1, not 1. That's why the second condition is `d < first`, not `d <= first`.
- **0 is a real answer.** In `"0a0b1"` the answer is 0, which is why the "none" marker is -1 and not 0.
- **Update order in the "new largest" case:** `second = first` must come before `first = d`.

## 11. Common mistakes
- Writing `first = d; second = first;`: both become `d`, and the old largest is lost.
- Using `d <= first` in the `else if`: a repeat of the largest becomes the second largest (`"abc1111"` would wrongly return 1).
- Starting `first` and `second` at 0: then `"abc"` returns 0 instead of -1, and `"0a1"` can't tell "0" from "none".
- Forgetting `c - '0'` and comparing the character codes as if they were digits when returning: you'd return 50 for '2'.

## 12. Pattern
**Track the top two (or top k) in one pass**, with "new best pushes the old best down".

Other problems with it: 414. Third Maximum Number, 628. Maximum Product of Three Numbers, 1913. Maximum Product Difference Between Two Pairs, 747. Largest Number At Least Twice of Others. It's also the idea behind 121. Best Time to Buy and Sell Stock: keep only the one number you need from the past.

## 13. Memory trick
**"Gold slides to silver; ties win nothing."**

Picture a tiny podium with a gold step and a silver step. When a bigger digit arrives, the gold winner steps down to silver and the newcomer takes gold. A digit between the two bumps silver. A digit that ties gold just stands there with no medal. At the end, whoever is on silver is your answer, and an empty silver step means -1.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Only digits count, repeats count once, and I return the second largest different digit, or -1. So '1111' is -1, and 0 is a valid answer."
2. **Brute force:** "Put the digits in a set and take the second from the top. O(n) time, but it allocates set nodes."
3. **Spot the waste:** "I only need the top two values, not all of them."
4. **The improvement:** "Two variables, `first` and `second`, starting at -1. A bigger digit shifts first into second; a digit strictly between them replaces second; anything else is ignored. O(n) time, O(1) space."
5. **Edge cases:** no digits, one repeated digit, the answer being 0, digits already in increasing or decreasing order, a string of length 1.
6. **What interviewers look for:** the correct update order, the strict comparison that ignores repeats, a sentinel that can't be confused with a real digit, and passing the string by `const` reference. A good follow-up to offer: "For the k-th largest among many values I'd use a min-heap of size k; for just the top two, two variables are enough."
