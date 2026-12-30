# 2053. Kth Distinct String in an Array (Easy) · Daily Question, 2026-12-30

## 1. Problem in simple words
A string is **distinct** if it appears exactly once in the array. Going through the array from left to right, return the `k`-th distinct string you meet. If there are fewer than `k` distinct strings, return an empty string `""`.

Constraints: `1 <= k <= arr.length <= 1000`, each string has 1 to 5 lowercase letters.

## 2. Example
- `arr = ["d", "b", "c", "b", "c", "a"]`, `k = 2` → `"a"` (the distinct strings, in order, are "d" and "a")
- `arr = ["aaa", "aa", "a"]`, `k = 1` → `"aaa"` (all three are distinct)
- `arr = ["a", "b", "a"]`, `k = 3` → `""` (only "b" is distinct)

## 3. Brute force
For each string, count how many times it appears by scanning the whole array. If the count is 1, it's distinct; count it, and when you reach the `k`-th one, return it.

Steps:
- For each position `i`:
  - Count how many strings in the array equal `arr[i]`.
  - If the count is 1, lower `k` by one. If `k` reaches 0, return `arr[i]`.
- Return `""`.

```cpp
string kthDistinct(vector<string>& arr, int k) {
    for (auto& s : arr)
        if (count(arr.begin(), arr.end(), s) == 1 && --k == 0) return s;
    return "";
}
```
- `string kthDistinct(vector<string>& arr, int k) {`: takes the array by reference and `k`, returns a string.
- `for (auto& s : arr)`: look at each string in order. `auto&` means "the real element, whatever its type, not a copy".
- `if (count(arr.begin(), arr.end(), s) == 1 && --k == 0) return s;`: `count` scans the whole array for copies of `s`. If there's exactly one (itself), lower `k`; if that makes it 0, this is the one. `&&` only runs the right side when the left side is true, so `k` only drops for distinct strings.
- `return "";`: fewer than `k` distinct strings.
- `}`: end of the function.

**Why it's slow:** each `count` scans all n strings, so the total is n × n = 1,000,000 string comparisons for n = 1000. That passes here, but it's wasteful: the same counting is repeated for every copy of every string.

Analogy: to find which students in a class have a unique name, the teacher walks round the whole class once for every single student, asking "anyone else called this?"

## 4. Optimized logic: turn each string into a number, sort the numbers, count with binary search
Two observations make this fast:
1. A string has at most 5 lowercase letters, so it can be turned into a single small number, like reading it as a number in base 27 (`'a' = 1`, ..., `'z' = 26`; 0 is never used, so "a" and "aa" get different numbers). The largest number is under 27^5 = 14,348,907, which fits easily in an `int`. Comparing two ints is much cheaper than comparing two strings.
2. If you sort the numbers, all copies of the same string sit next to each other. Then, for any string, a binary search (`equal_range`) finds the block of its copies in about 10 steps, and the block's length is its count.

Steps:
- Make `code[i]` = the number for `arr[i]`.
- Copy `code` into `sorted` and sort it.
- Walk `i` from left to right (the original order matters):
  - Find the block of `code[i]` in `sorted` with `equal_range`.
  - If the block has length 1, the string is distinct: lower `k`. If `k` reaches 0, return `arr[i]`.
- Return `""`.

Why this helps:
- **Runtime:** encoding is at most 5 steps per string; sorting is O(n log n); each lookup is O(log n). Total O(n log n), about 10,000 int operations for n = 1000, instead of a million string comparisons.
- **Memory:** two `int` arrays of size n (8 KB for n = 1000). No strings are copied and nothing is hashed.
- **Why not a hash map?** The usual solution, `unordered_map<string, int>` for counts, is also O(n) on average and is a fine answer. But it allocates a heap node and copies a string for every different word, and hashing strings costs time. Two plain int vectors are smaller and faster in practice. The trade-off: the encoding only works because strings are short (5 letters); for long strings, use the hash map.

Analogy: a library gives every book a number, then sorts the numbers on one shelf. To check whether a book has duplicates, the librarian jumps straight to its number on the sorted shelf and looks at how many copies stand together, instead of walking round the whole library.

## 5. Key concepts
- **Encoding a short string as a number:** treat letters as digits in base 27, using 1 to 26 so that no letter is 0. Why it helps: int comparisons are faster than string comparisons, and ints need no heap memory. Analogy: turning a car's number plate into one ID number for a database.
- **Why base 27 and not 26:** with `'a' = 0`, "a" and "aa" would both be 0. Starting the letters at 1 makes every string's number unique.
- **Sorting groups equal items together:** after `sort`, duplicates are neighbours. Analogy: sorting a pile of socks by colour so pairs end up side by side.
- **`equal_range`:** on a sorted range, it returns two positions, the first copy of a value and one past the last copy, using binary search. `hi - lo` is how many copies there are. Analogy: in a sorted phone book, opening to the first "Sharma" and the first name after the last "Sharma", then counting the pages between.
- **Structured binding `auto [lo, hi] = ...`:** C++17/20 syntax that unpacks a pair into two named variables in one line.
- **Short-circuit `&&`:** in `hi - lo == 1 && --k == 0`, `--k` runs only when the string is distinct.
- **`--k`:** lowers `k` by one first, then gives the new value, so `--k == 0` means "this was the k-th one".
- **Keeping the original order:** we search in the sorted copy but walk the original array, because the problem asks for the k-th in order of appearance.

## 6. Code
```cpp
class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        int n = arr.size();
        vector<int> code(n);                  // each string as one number
        for (int i = 0; i < n; ++i)
            for (char c : arr[i]) code[i] = code[i] * 27 + (c - 'a' + 1);  // 'a'=1 ... 'z'=26
        vector<int> sorted = code;
        sort(sorted.begin(), sorted.end());   // equal strings now sit together
        for (int i = 0; i < n; ++i) {
            auto [lo, hi] = equal_range(sorted.begin(), sorted.end(), code[i]);  // all copies of it
            if (hi - lo == 1 && --k == 0) return arr[i];  // appears once, and it's the k-th such
        }
        return "";
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call the function.
- `string kthDistinct(vector<string>& arr, int k) {`: takes the array by reference (no copy) and `k`; returns the answer string.
- `int n = arr.size();`: the number of strings, stored as an `int` (`size()` is unsigned, and the cast is safe for 1,000 items).
- `vector<int> code(n);                  // each string as one number`: n ints, all starting at 0.
- `for (int i = 0; i < n; ++i)`: for each string...
- `for (char c : arr[i]) code[i] = code[i] * 27 + (c - 'a' + 1);  // 'a'=1 ... 'z'=26`: ...go through its letters. Each step shifts the number one "digit" left (×27) and adds the new letter's value. `c - 'a'` turns `'a'..'z'` into 0..25, and `+ 1` makes it 1..26.
- `vector<int> sorted = code;`: a copy of the codes that we can sort without losing the original order.
- `sort(sorted.begin(), sorted.end());   // equal strings now sit together`: sort the copy.
- `for (int i = 0; i < n; ++i) {`: walk the strings in their original order.
- `auto [lo, hi] = equal_range(sorted.begin(), sorted.end(), code[i]);  // all copies of it`: binary-search the block of equal codes. `lo` points at the first copy and `hi` just past the last.
- `if (hi - lo == 1 && --k == 0) return arr[i];  // appears once, and it's the k-th such`: one copy means distinct; count it, and return it if it's the k-th.
- `}`: end of the loop.
- `return "";`: fewer than k distinct strings.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`arr = ["d", "b", "c", "b", "c", "a"]`, `k = 2`)
Codes (single letters, so code = letter value): `d = 4, b = 2, c = 3, b = 2, c = 3, a = 1`.

`code = [4, 2, 3, 2, 3, 1]`, `sorted = [1, 2, 2, 3, 3, 4]`.

| i | arr[i] | code | block in sorted | copies | distinct? | k after |
|---|---|---|---|---|---|---|
| 0 | "d" | 4 | [4] | 1 | yes | 1 |
| 1 | "b" | 2 | [2, 2] | 2 | no | 1 |
| 2 | "c" | 3 | [3, 3] | 2 | no | 1 |
| 3 | "b" | 2 | [2, 2] | 2 | no | 1 |
| 4 | "c" | 3 | [3, 3] | 2 | no | 1 |
| 5 | "a" | 1 | [1] | 1 | yes | 0 → return "a" |

Answer: `"a"`.

A longer code, for feel: `"ab"` = 1 × 27 + 2 = 29, and `"ba"` = 2 × 27 + 1 = 55, so different orders give different numbers.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (count for each) | O(n² · L) | O(1) | rescans the array for every string, L = string length |
| Hash map of counts | O(n · L) average | O(n) strings on the heap | hashes and copies every word |
| Encode + sort + binary search (ours) | O(n log n) | O(n) ints | int compares only, no hashing |

With `n <= 1000` and `L <= 5`, log n is about 10, so our version does a few thousand cheap int operations. Trade-off: the hash map has the better big-O on paper, but for this input size the int arrays are faster in practice and use less memory. The encoding trick only works because the strings are short.

## 10. Tricky parts
- **"Distinct" means appears exactly once**, not "different from its neighbour" and not "the first time you see it".
- **Order of appearance:** walk the original array, not the sorted one.
- **"a" vs "aa":** letters must start at 1, not 0, or their codes collide.
- **Return `""`** when there are fewer than k distinct strings.

## 11. Common mistakes
- Counting a string as distinct the first time you see it, before knowing whether it repeats later.
- Returning the k-th distinct string in sorted order instead of array order.
- Using `c - 'a'` without `+ 1`, so different strings share a code.
- Lowering `k` for every string instead of only distinct ones.

## 12. Pattern
**Count first, then answer in order (two passes).** First learn how often each item appears, then walk again in the original order and use those counts. Here the counting is done with sort + binary search; a hash map or a fixed-size count array works the same way.

Other problems that use it:
- 387. First Unique Character in a String
- 1207. Unique Number of Occurrences
- 242. Valid Anagram (counts, from Day 1)
- 347. Top K Frequent Elements (counts, from Day 1)
- 2273. Find Resultant Array After Removing Anagrams

## 13. Memory trick
**"Number them, line them up, look for loners."**

Picture every word wearing a jersey number. Everyone lines up sorted by jersey number, so twins stand side by side. Then you walk down the original queue, and for each person you glance at the sorted line: if nobody else wears their number, they're a loner. The k-th loner wins.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Distinct means it appears exactly once in the whole array. I return the k-th such string in the original order, or empty if there aren't k."
2. **Brute force first:** "For each string, count its copies by scanning. O(n²) comparisons."
3. **Spot the waste:** "I recount the same strings many times. I should count each one once, then make a second pass in order."
4. **The standard improvement:** "A hash map from string to count, then a second pass. O(n) average time, O(n) space." Say this first; it's the answer most interviewers expect.
5. **The extra optimisation:** "Since strings have at most 5 letters, I can encode each as an int in base 27 and use sort plus binary search, or even sort pairs. That avoids hashing strings and is faster for small inputs, at O(n log n)." This shows you use the constraints.
6. **Edge cases:** all strings the same (answer ""), all distinct (answer `arr[k - 1]`), k larger than the number of distinct strings, strings that are prefixes of each other like "a" and "aa".
7. **What interviewers look for:** the two-pass idea (count, then scan in order), keeping the original order, and reading the constraints for shortcuts. Being able to compare the hash map and the encoded-int version, and say when each is better, is a strong signal.
