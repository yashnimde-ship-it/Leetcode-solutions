# 125. Valid Palindrome (Easy)

## 1. Problem in simple words
You get a sentence `s`. First, throw away everything that is not a letter or a digit (spaces, commas, colons and so on) and treat capital and small letters as the same. Then answer: does what's left read the same forwards and backwards? Return `true` if yes, `false` if no.

## 2. Example
- `s = "A man, a plan, a canal: Panama"` → `true`. After cleaning it becomes `"amanaplanacanalpanama"`, which reads the same both ways.
- `s = "race a car"` → `false`. After cleaning it is `"raceacar"`, and backwards that's `"racaecar"`.
- `s = " "` → `true`. After cleaning nothing is left, and an empty string counts as a palindrome.

## 3. Brute force
The simplest idea: actually build the cleaned string, make a reversed copy, and compare the two.

Steps:
- Make a new empty string `clean`.
- Go through `s`. For each letter or digit, add its small-letter version to `clean`.
- Make a copy of `clean` and reverse the copy.
- Return whether the two strings are equal.

```cpp
string clean;
for (char c : s)
    if (isalnum(c)) clean += tolower(c);
string rev = clean;
reverse(rev.begin(), rev.end());
return clean == rev;
```
- `string clean;`: an empty string that will hold only the useful characters.
- `for (char c : s)`: look at every character of `s`, one by one.
- `if (isalnum(c)) clean += tolower(c);`: if it's a letter or digit, add it in small-letter form.
- `string rev = clean;`: make a full copy of the cleaned string.
- `reverse(rev.begin(), rev.end());`: flip the copy back to front.
- `return clean == rev;`: palindrome only if the string equals its reverse.

**Why it's not the best:** the time is fine, O(n), but it builds two extra strings of up to 2,00,000 characters each. That's extra memory and extra copying that we don't need. It also always reads the whole string, even when the very first and last characters already don't match.

Analogy: to check if a word written on a long banner is a palindrome, you copy it onto a second banner, then copy that again in reverse, then compare the two banners. You did a lot of writing just to answer a yes/no question.

## 4. Optimized logic
**Two pointers, one from each end, walking towards the middle.** Compare the characters directly inside `s`, skipping the junk as we go. No new strings.

Steps:
- Put `left` at the first index and `right` at the last index.
- While `left < right`:
  - Move `left` forward past anything that isn't a letter or digit.
  - Move `right` backward past anything that isn't a letter or digit.
  - Compare the two characters in small-letter form. If different, return `false` immediately.
  - Move both pointers one step inwards.
- If they meet without a mismatch, return `true`.

Why this helps:
- **Memory:** no copy, no reversed copy, just two integers. O(1) extra space.
- **Runtime:** we touch each character at most once, and we stop at the first mismatch (early return), so a non-palindrome is often answered after a few steps.

Analogy: two friends stand at the two ends of a queue of people wearing letter T-shirts. Each friend ignores anyone wearing a blank shirt, and at each step they shout their letters. The moment the letters differ, they stop: no need to walk the whole queue.

## 5. Key concepts
- **Two pointers (from both ends):** two index variables that start at opposite ends and move towards each other. It helps here because a palindrome is all about "first vs last, second vs second-last". Everyday analogy: folding a paper strip in half to see if both halves match.
- **`isalnum` and `tolower`:** `isalnum(c)` says whether `c` is a letter or a digit; `tolower(c)` turns `'A'` into `'a'` and leaves other characters alone. They do the "cleaning" on the fly, so we never build a cleaned string. Analogy: a ticket checker who ignores people without tickets instead of making them leave the queue first.
- **`(unsigned char)` cast:** these functions expect a value from 0 to 255. A plain `char` can be negative on some systems for unusual characters, which is undefined behaviour. Casting to `unsigned char` keeps it safe. It costs nothing at runtime.
- **Early return:** as soon as we find one mismatch, the answer is known. Analogy: if the first ingredient in a recipe is missing, you don't check the other ten.
- **O(1) extra space:** the memory we use doesn't grow with the input. Here it's only `left` and `right`.

## 6. Code
```cpp
class Solution {
public:
    bool isPalindrome(string s) {
        int left = 0, right = (int)s.size() - 1;  // one pointer at each end
        while (left < right) {
            // skip anything that is not a letter or digit
            while (left < right && !isalnum((unsigned char)s[left])) left++;
            while (left < right && !isalnum((unsigned char)s[right])) right--;
            // compare ignoring upper/lower case
            if (tolower((unsigned char)s[left]) != tolower((unsigned char)s[right]))
                return false;  // mismatch: not a palindrome
            left++;
            right--;
        }
        return true;  // every pair matched
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wants our code inside a class named `Solution`.
- `public:`: makes the function below callable from outside the class (LeetCode's tester calls it).
- `bool isPalindrome(string s) {`: the function takes the string and returns `true` or `false`.
- `int left = 0, right = (int)s.size() - 1;`: `left` starts at the first character, `right` at the last. `s.size()` is an unsigned number, so `(int)` turns it into a normal signed int before subtracting 1. Without the cast, an empty string would give a huge number instead of -1.
- `while (left < right) {`: keep going while the pointers haven't met or crossed.
- `while (left < right && !isalnum((unsigned char)s[left])) left++;`: move `left` forward while it sits on a space or punctuation. The `left < right` check stops it from running past `right`.
- `while (left < right && !isalnum((unsigned char)s[right])) right--;`: same thing for `right`, moving backward.
- `if (tolower((unsigned char)s[left]) != tolower((unsigned char)s[right]))`: compare the two characters, both made small-letter, so `'A'` and `'a'` count as equal.
- `return false;`: they differ, so it can't be a palindrome. We stop right here.
- `left++;`: this pair matched, move `left` one step right.
- `right--;`: and move `right` one step left.
- `}`: end of the main loop.
- `return true;`: the pointers met and every pair matched.
- `}`: end of the function.
- `};`: end of the class (the semicolon is required after a class in C++).

## 8. Dry run (`s = "A man, a plan, a canal: Panama"`)
Indexes 0 to 29. The string has 30 characters.

| Step | left → char | right → char | Compare | Result |
|---|---|---|---|---|
| 1 | 0 → `A` | 29 → `a` | a vs a | match |
| 2 | 1 is space, skip to 2 → `m` | 28 → `m` | m vs m | match |
| 3 | 3 → `a` | 27 → `a` | a vs a | match |
| 4 | 4 → `n` | 26 → `n` | n vs n | match |
| 5 | 5 `,` and 6 space skipped → 7 `a` | 25 → `a` | a vs a | match |
| 6 | 8 space skipped → 9 `p` | 24 → `P` | p vs p | match |
| ... | ... | ... | ... | all match |
| end | pointers meet in the middle | | | return `true` |

For `"race a car"`: `r`/`r`, `a`/`a`, `c`/`c`, `e`/`a` → mismatch → return `false` after just 4 comparisons.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force | O(n) | O(n) | builds a cleaned string and a reversed copy |
| Optimized | O(n) | O(1) | each character is looked at once; only two integers |

Trade-off: none here. The two-pointer version is at least as fast and uses far less memory. One small note: the signature takes `string s` by value, which LeetCode fixed for us, so that copy is not something we can remove.

## 10. Tricky parts
- **A string with only punctuation** like `".,"`: the skip loops must stop at `left < right`, otherwise the pointers run off the string.
- **Digits count:** `"0P"` is `false`. Digits are kept, not thrown away.
- **Case:** `'A'` must equal `'a'`, so always compare after `tolower`.
- **Empty after cleaning** is a palindrome: return `true`.

## 11. Common mistakes
- Forgetting the `left < right` guard inside the skip loops, which causes reading outside the string.
- Using `isalpha` instead of `isalnum`, which wrongly throws away digits.
- Comparing before converting case.
- Writing `s.size() - 1` without the `(int)` cast; on an empty string this wraps around to a huge number.
- Moving only one pointer after a match, so the loop never ends or compares the wrong pair.

## 12. Pattern
**Two pointers from both ends (converging pointers).** Also used in:
- 344. Reverse String
- 680. Valid Palindrome II
- 167. Two Sum II (today's Day 2 problem)
- 11. Container With Most Water
- 15. 3Sum

## 13. Memory trick
**"Skip the junk, match the ends, meet in the middle."**
Picture two security guards walking from the two ends of a corridor towards each other. Each guard walks past empty chairs (junk), stops at the next person, and they shout names. A wrong name means the alarm goes off. If they meet in the middle with no alarm, everything is fine.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "So I ignore everything except letters and digits, ignore case, and check if it reads the same both ways. Is an empty result a palindrome? Yes, I'll return true."
2. **Brute force:** "The simplest way is to build a cleaned lowercase string, reverse a copy and compare. That's O(n) time but O(n) extra space."
3. **Spot the waste:** "I don't actually need the new strings. A palindrome only needs the first character compared with the last, the second with the second-last, and so on."
4. **The improvement:** "I'll use two pointers from both ends, skip non-alphanumeric characters on the fly, compare in lowercase, and return false at the first mismatch. That's O(n) time and O(1) extra space."
5. **Edge cases:** "Strings with only punctuation, an empty string, digits like `0P`, mixed case."
6. **What interviewers look for:** that you notice the extra memory and remove it, that your skip loops can't go out of bounds, and that you mention the `unsigned char` safety detail. Clean pointer movement with no off-by-one errors is the real test here.
