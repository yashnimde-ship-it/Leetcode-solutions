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

The label: the word's letters sorted alphabetically. "eat", "tea" and "ate" all sort to "aet". "tan" and "nat" sort to "ant".

Steps:
- Make a hash map from label → list of words.
- For each word, sort a copy of it to get its label, and add the word to that label's list.
- At the end, every list in the map is one group.

Analogy: a post office. Every letter has a PIN code. The sorter doesn't compare letters with each other; they just read each PIN code and drop the letter in the matching pigeonhole. Anagrams share the same "PIN code" (sorted letters).

## 5. Key concepts
- **Canonical key (signature):** a standard form that is the same for everything that "belongs together". It helps because comparing everything with everything becomes "compute one key per item". Everyday analogy: Aadhaar number. Two records with the same Aadhaar number are the same person, no matter how the name is spelled.
- **Hash map of lists (`unordered_map<string, vector<string>>`):** each key points to a growing list. It helps because finding the right bucket is O(1) on average. Analogy: labelled pigeonholes in a staff room.
- **Sorting a string:** `sort(key.begin(), key.end())` rearranges the letters alphabetically. For a word of length `k` it costs O(k log k).
- **Structured bindings (`auto& [key, words]`):** a C++17 feature that unpacks a map entry into two named variables, so the code reads cleanly.
- **Alternative key (counting):** instead of sorting, build a key from the 26 letter counts (e.g. "1#0#0#...#1#"). That's O(k) per word, useful when words are long.

## 6. Code
```cpp
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;   // sorted word -> its group
        for (const string& word : strs) {
            string key = word;
            sort(key.begin(), key.end());               // anagrams share this key
            groups[key].push_back(word);
        }
        vector<vector<string>> result;
        for (auto& [key, words] : groups) {
            result.push_back(words);                    // one list per group
        }
        return result;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer in a class called `Solution`.
- `public:`: makes the function usable from outside the class, so LeetCode can call it.
- `vector<vector<string>> groupAnagrams(vector<string>& strs) {`: takes the word list by reference (no copy) and returns a list of groups, where each group is a list of words.
- `unordered_map<string, vector<string>> groups;`: an empty map. Key = sorted letters, value = all words with those letters.
- `for (const string& word : strs) {`: goes through each word. `const` means we promise not to change it, and `&` avoids copying it.
- `string key = word;`: makes a copy of the word, because we want to sort the copy, not the original.
- `sort(key.begin(), key.end());`: sorts the copy's letters, so "tea" becomes "aet".
- `groups[key].push_back(word);`: finds the list for this key (creating an empty one if it's new) and adds the original word to it.
- `}`: closes the loop.
- `vector<vector<string>> result;`: the final answer, empty for now.
- `for (auto& [key, words] : groups) {`: goes through every entry in the map, unpacking it into `key` and `words`.
- `result.push_back(words);`: adds that group to the answer.
- `}`: closes the loop.
- `return result;`: gives back all the groups.
- `}`: closes the function.
- `};`: closes the class.

## 8. Dry run (`["eat", "tea", "tan", "ate", "nat", "bat"]`)
| word | key (sorted) | groups map after |
|------|--------------|------------------|
| eat | aet | aet: [eat] |
| tea | aet | aet: [eat, tea] |
| tan | ant | aet: [eat, tea], ant: [tan] |
| ate | aet | aet: [eat, tea, ate], ant: [tan] |
| nat | ant | aet: [eat, tea, ate], ant: [tan, nat] |
| bat | abt | aet: [eat, tea, ate], ant: [tan, nat], abt: [bat] |

Result: `[[eat, tea, ate], [tan, nat], [bat]]` (in some order).

## 9. Time and space complexity
Let `n` = number of words and `k` = length of the longest word.

| Approach | Time | Extra space |
|----------|------|-------------|
| Compare every pair (brute force) | O(n² × k) | O(n) |
| Sorted-letter key (our code) | O(n × k log k) | O(n × k) |
| Letter-count key | O(n × k) | O(n × k) |

Space is O(n × k) because the map stores every word (and every key).

## 10. Tricky parts
- **Sort a copy, store the original.** If you sort `word` itself, the output would contain "aet" instead of "eat".
- **Empty string** is a valid word. Its key is "" and it forms its own group. The code handles this naturally.
- **Order doesn't matter.** LeetCode accepts groups in any order, so an `unordered_map` is fine.
- **Count key needs a separator.** If you build a key from counts, use a separator like `#`. Otherwise counts like 1,11 and 11,1 could produce the same text "111".

## 11. Common mistakes
- Sorting the original word instead of a copy.
- Using `map` instead of `unordered_map`. It works but adds an O(log n) factor per lookup.
- Copying each word unnecessarily in the loop (`for (string word : strs)`). It still works, just slower.
- Trying to return the map directly; you have to convert it into `vector<vector<string>>`.

## 12. Pattern
**Group by canonical key.** Whenever items should be grouped by "sameness" under some rule, invent a key that is identical for items in the same group, then use a hash map from key to list.

Related problems: 242. Valid Anagram (the comparison this builds on), 249. Group Shifted Strings, 290. Word Pattern, 1. Two Sum (hash map lookup), 2273. Find Resultant Array After Removing Anagrams.

## 13. Memory trick
**"Sort the letters, find the pigeonhole."**

Picture the post office sorting room. Every word walks in, quickly lines up its letters in alphabetical order to read its "PIN code" (eat → aet), and jumps into the pigeonhole with that code. At closing time, you empty each pigeonhole into one bundle. Same code, same bundle.

## 14. Interview takeaway
How to talk through it out loud:
- **Restate and confirm:** "I need to group words that are anagrams. Any order is fine? Only lowercase letters? Can there be empty strings or duplicates?"
- **Give the brute force:** "I could compare every pair with an anagram check. That's O(n² × k), which is too slow for 10,000 words."
- **Spot the waste:** "Each word is compared with many others, but anagrams share something I can compute alone: their sorted letters."
- **Give the improvement:** "I'll use the sorted word as a key in a hash map from key to list. That's O(n × k log k) time and O(n × k) space."
- **Mention the optimization:** "If words are long, a 26-count key gives O(n × k) time instead, because building it doesn't need sorting."
- **Edge cases:** empty string, single word, all words anagrams of each other, no anagrams at all.
- **What interviewers look for:** the jump from "compare pairs" to "compute a signature and bucket". That idea, turning comparison into hashing, is reusable everywhere, so say it in those words.
