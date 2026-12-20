# 49. Group Anagrams (Medium)

## 1. Problem in simple words
You get a list of words `strs`. Put words that are anagrams of each other (same letters, same counts, different order) into the same group. Return all the groups. The groups, and the words inside them, can be in any order.

## 2. Example
`strs = ["eat", "tea", "tan", "ate", "nat", "bat"]`

Output (any order): `[["bat"], ["nat", "tan"], ["ate", "eat", "tea"]]`

- "eat", "tea" and "ate" all use e, a, t.
- "tan" and "nat" both use t, a, n.
- "bat" has no partner, so it sits alone.

Other examples: `[""]` → `[[""]]`, and `["a"]` → `[["a"]]`.

## 3. Brute force
Idea: take each word that isn't grouped yet, start a new group with it, then compare it with every remaining word using an anagram check (like problem 242).

Steps:
- Keep a `used` flag for every word.
- For each unused word `i`, start a new group.
- Compare it with every later unused word `j`. If they're anagrams, add `j` to the group and mark it used.

```cpp
vector<bool> used(n, false);
for (int i = 0; i < n; i++) {
    if (used[i]) continue;
    vector<string> group = {strs[i]};
    for (int j = i + 1; j < n; j++)
        if (!used[j] && isAnagram(strs[i], strs[j])) {
            group.push_back(strs[j]);
            used[j] = true;
        }
    result.push_back(group);
}
```
- `vector<bool> used(n, false);`: one flag per word, all false at first.
- `if (used[i]) continue;`: skip words already placed in a group.
- `vector<string> group = {strs[i]};`: start a new group with this word.
- The inner loop checks every later word with an anagram helper.
- `group.push_back(strs[j]); used[j] = true;`: add the match and mark it as placed.
- `result.push_back(group);`: save the finished group.

**Why it's slow:** for `n` words of length `k`, we compare roughly `n × n / 2` pairs, and each comparison costs O(k). That's O(n² × k). With 10,000 words that's tens of millions of comparisons.

Analogy: sorting a pile of exam papers by roll number by picking one paper and then flipping through the entire pile to find all its matches, again and again.

## 4. Optimized logic
Give every word a **label** (key) that is identical for all its anagrams. Then just put each word in the bucket for its label.

A first idea for the label is the word's letters sorted alphabetically ("eat", "tea" and "ate" all sort to "aet"). That works, but sorting a word of length `k` costs O(k log k).

The faster label: **count the letters.** Every anagram has exactly the same number of a's, b's, ..., z's. So we build a 26-character string where position 0 holds the count of 'a', position 1 the count of 'b', and so on. Counting is one pass over the word, O(k), with no sorting.

Steps:
- Make a hash map from label → list of words, and reserve space for it.
- For each word, build its 26-count label and add the word to that label's list (moving it, not copying it).
- At the end, move every list from the map into the answer.

Analogy: a post office. Every letter has a PIN code. The sorter doesn't compare letters with each other; they just read each PIN code and drop the letter in the matching pigeonhole. Here the "PIN code" is a word's letter-count card: "1 a, 1 e, 1 t" for eat, tea and ate alike. Filling in a count card is quicker than rearranging the letters.

## 5. Key concepts
- **Canonical key (signature):** a standard form that is the same for everything that "belongs together". It helps because comparing everything with everything becomes "compute one key per item". Everyday analogy: Aadhaar number. Two records with the same Aadhaar number are the same person, no matter how the name is spelled.
- **Count key instead of sorted key:** `string key(26, 0)` makes a string of 26 zero characters, and `key[c - 'a']++` adds one in the slot for each letter. Words are at most 100 letters long on LeetCode, so every count fits in one `char`. It helps because building it is O(k), while sorting is O(k log k). Analogy: a tally sheet with 26 boxes. You make one stroke per letter instead of lining all the letters up.
- **Hash map of lists (`unordered_map<string, vector<string>>`):** each key points to a growing list. It helps because finding the right bucket is O(1) on average. Analogy: labelled pigeonholes in a staff room.
- **`reserve()`:** sets aside enough room in the map (and in the result vector) up front, so they don't keep regrowing and rehashing.
- **`std::move`:** `move(word)` hands the word's memory over to the group instead of copying every character. It helps because copying thousands of strings is wasted work. Analogy: handing someone your file folder, instead of photocopying every page and keeping the original. The original variable is left empty, which is fine because we never use it again.
- **Structured bindings (`auto& [key, words]`):** a C++17 feature that unpacks a map entry into two named variables, so the code reads cleanly.

## 6. Code
```cpp
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;
        groups.reserve(strs.size() * 2);
        for (string& word : strs) {
            string key(26, 0);                  // 26 letter counts as the key
            for (char c : word) key[c - 'a']++;
            groups[key].push_back(move(word));  // move, no copy
        }
        vector<vector<string>> result;
        result.reserve(groups.size());
        for (auto& [key, words] : groups) {
            result.push_back(move(words));
        }
        return result;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer in a class called `Solution`.
- `public:`: makes the function usable from outside the class, so LeetCode can call it.
- `vector<vector<string>> groupAnagrams(vector<string>& strs) {`: takes the word list by reference (no copy) and returns a list of groups, where each group is a list of words.
- `unordered_map<string, vector<string>> groups;`: an empty map. Key = 26-letter count string, value = all words with those counts.
- `groups.reserve(strs.size() * 2);`: books enough space for the worst case (every word in its own group), so the map doesn't rehash as it fills.
- `for (string& word : strs) {`: goes through each word by reference. It's not `const` here because we're going to move it.
- `string key(26, 0);`: makes a string of 26 characters, all with value 0. Slot 0 is for 'a', slot 25 for 'z'.
- `for (char c : word) key[c - 'a']++;`: for each letter, adds 1 to its slot. `c - 'a'` turns 'a' into 0, 'b' into 1, and so on.
- `groups[key].push_back(move(word));`: finds the list for this key (creating an empty one if new) and moves the word into it without copying.
- `}`: closes the loop.
- `vector<vector<string>> result;`: the final answer, empty for now.
- `result.reserve(groups.size());`: we know exactly how many groups there are, so we book that many slots.
- `for (auto& [key, words] : groups) {`: goes through every entry in the map, unpacking it into `key` and `words`.
- `result.push_back(move(words));`: moves the whole group into the answer, again without copying the strings.
- `}`: closes the loop.
- `return result;`: gives back all the groups.
- `}`: closes the function.
- `};`: closes the class.

## 8. Dry run (`["eat", "tea", "tan", "ate", "nat", "bat"]`)
Only non-zero counts are shown inside each key.

| word | key (letter counts) | groups map after |
|------|---------------------|------------------|
| eat | a1 e1 t1 | {a1e1t1: [eat]} |
| tea | a1 e1 t1 | {a1e1t1: [eat, tea]} |
| tan | a1 n1 t1 | {a1e1t1: [eat, tea], a1n1t1: [tan]} |
| ate | a1 e1 t1 | {a1e1t1: [eat, tea, ate], a1n1t1: [tan]} |
| nat | a1 n1 t1 | {a1e1t1: [eat, tea, ate], a1n1t1: [tan, nat]} |
| bat | a1 b1 t1 | {a1e1t1: [eat, tea, ate], a1n1t1: [tan, nat], a1b1t1: [bat]} |

Result: `[[eat, tea, ate], [tan, nat], [bat]]` (in some order).

## 9. Time and space complexity
Let `n` = number of words and `k` = length of the longest word.

| Approach | Time | Extra space |
|----------|------|-------------|
| Compare every pair (brute force) | O(n² × k) | O(n) |
| Sorted-letter key | O(n × k log k) | O(n × k) |
| Letter-count key (our code) | O(n × k) | O(n × k) |

The count key is always 26 characters, so hashing it costs the same for every word. Moving instead of copying keeps the extra memory to the map itself.

## 10. Tricky parts
- **Counts fit in a `char` here.** LeetCode limits each word to 100 letters, and a `char` can hold up to 127. For much longer words, use a key built from `int` counts with separators, like "1#0#0#...".
- **The key isn't readable text.** It holds raw byte values (0, 1, 2...), not the characters '0', '1', '2'. That's fine, because we only use it to compare and hash.
- **Moved-from words are empty.** After `move(word)`, `strs[i]` is left empty. That's allowed because the function doesn't use `strs` again.
- **Empty string** is a valid word. Its key is 26 zeros and it forms its own group.
- **Order doesn't matter.** LeetCode accepts groups in any order, so an `unordered_map` is fine.

## 11. Common mistakes
- Building the count key as plain text without separators (e.g. "11" + "1" vs "1" + "11"), which can make two different words share a key. Our fixed 26-slot key avoids this because each slot is one position.
- Using `int count[26]` as the map key. Plain arrays can't be hashed by `unordered_map`, which is why we use a `string`.
- Forgetting `move` and copying every word. It still works, just slower.
- Using `map` instead of `unordered_map`. It works but adds an O(log n) factor per lookup.
- Trying to return the map directly; you have to convert it into `vector<vector<string>>`.

## 12. Pattern
**Group by canonical key.** Whenever items should be grouped by "sameness" under some rule, invent a key that is identical for items in the same group, then use a hash map from key to list.

Related problems: 242. Valid Anagram (the comparison this builds on), 249. Group Shifted Strings, 290. Word Pattern, 1. Two Sum (hash map lookup), 2273. Find Resultant Array After Removing Anagrams.

## 13. Memory trick
**"Fill the 26-box tally card, find the pigeonhole."**

Picture the post office sorting room. Every word walks in and fills in a little card with 26 boxes, making one tally stroke per letter (eat → one stroke under a, e and t). It then hands its whole bag over (moved, not photocopied) to the pigeonhole matching that card. At closing time, you hand each pigeonhole's bundle straight to the answer. Same card, same bundle.

## 14. Interview takeaway
How to talk through it out loud:
- **Restate and confirm:** "I need to group words that are anagrams. Any order is fine? Only lowercase letters? How long can each word be?" The last question decides whether counts fit in a `char`.
- **Give the brute force:** "I could compare every pair with an anagram check. That's O(n² × k), which is too slow for 10,000 words."
- **Spot the waste:** "Each word is compared with many others, but anagrams share something I can compute alone: a signature."
- **Give the first improvement:** "The sorted word works as a key in a hash map. That's O(n × k log k)."
- **Give the best version:** "Even better, a 26-slot letter-count key is O(k) to build, so the whole thing is O(n × k) time and O(n × k) space. I reserve the map and move strings to avoid extra copying."
- **Edge cases:** empty string, single word, all words anagrams of each other, no anagrams at all.
- **What interviewers look for:** the jump from "compare pairs" to "compute a signature and bucket", and then knowing that counting beats sorting for a small alphabet. Showing both steps in order proves you can keep improving a solution, not just write one.
