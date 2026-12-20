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
Give every word a **label** (key) that is identical for all its anagrams. Then put each word in the group for its label.

A first idea for the label is the word's letters sorted alphabetically ("eat", "tea" and "ate" all sort to "aet"). That works, but sorting a word of length `k` costs O(k log k).

The faster label: **count the letters.** Every anagram has exactly the same number of a's, b's, ..., z's. So we build a 26-character string where position 0 holds the count of 'a', position 1 the count of 'b', and so on. Counting is one pass over the word, O(k).

To keep memory low, the hash map doesn't hold the groups themselves. It only remembers **which position in the answer** each label's group lives at. Words go straight into the answer, so nothing has to be moved across at the end.

Steps:
- Make a hash map from label → group index, and reserve room for at most one label per word.
- For each word, build its 26-count label.
- If the label is new, add an empty group at the end of the answer and remember its index.
- Move the word into its group.

Analogy: a post office. Every letter has a PIN code (the word's letter-count card). The sorter keeps a small register: "PIN 400001 → pigeonhole 7". Letters go straight into the pigeonholes; the register only stores numbers, not the letters themselves.

## 5. Key concepts
- **Canonical key (signature):** a standard form that is the same for everything that "belongs together". It helps because comparing everything with everything becomes "compute one key per item". Everyday analogy: Aadhaar number. Two records with the same Aadhaar number are the same person, no matter how the name is spelled.
- **Count key instead of sorted key:** `string key(26, 0)` makes a string of 26 zero characters, and `key[c - 'a']++` adds one in the slot for each letter. Words are at most 100 letters long on LeetCode, so every count fits in one `char`. It helps because building it is O(k), while sorting is O(k log k).
- **Map from key to index (`unordered_map<string, int>`):** the map stores only a number per group, and the groups live directly in `result`. It helps memory because each word is stored once, in its final place, and there's no second copy of the group structure to move at the end.
- **`try_emplace`:** `groupOf.try_emplace(key, value)` inserts the key with that value **only if the key isn't there yet**, and returns two things: an iterator `it` to the entry, and a `bool` `isNew`. It helps because one call both looks up and inserts. Analogy: a hostel warden who either gives you a new room number or tells you the room you already have, in one visit.
- **`reserve(strs.size())`:** there can't be more groups than words, so we book exactly that many slots up front. Not more, because over-reserving wastes memory.
- **`std::move`:** `move(word)` and `move(key)` hand over the string's memory instead of copying every character. Analogy: handing someone your file folder instead of photocopying every page. The original variable is left empty, which is fine because we don't use it again.
- **Structured bindings (`auto [it, isNew]`):** a C++17 feature that unpacks the pair returned by `try_emplace` into two named variables.

## 6. Code
```cpp
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, int> groupOf;     // letter-count key -> index in result
        groupOf.reserve(strs.size());
        vector<vector<string>> result;
        for (string& word : strs) {
            string key(26, 0);                  // 26 letter counts as the key
            for (char c : word) key[c - 'a']++;
            auto [it, isNew] = groupOf.try_emplace(move(key), (int)result.size());
            if (isNew) result.emplace_back();   // first word with this key: new group
            result[it->second].push_back(move(word));  // move, no copy
        }
        return result;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer in a class called `Solution`.
- `public:`: makes the function usable from outside the class, so LeetCode can call it.
- `vector<vector<string>> groupAnagrams(vector<string>& strs) {`: takes the word list by reference (no copy) and returns a list of groups.
- `unordered_map<string, int> groupOf;`: an empty map. Key = 26-letter count string, value = the index of that key's group inside `result`.
- `groupOf.reserve(strs.size());`: there are at most as many groups as words, so we book exactly that many slots.
- `vector<vector<string>> result;`: the final answer, empty for now. Groups are built directly in here.
- `for (string& word : strs) {`: goes through each word by reference. It's not `const` because we're going to move it.
- `string key(26, 0);`: makes a string of 26 characters, all with value 0. Slot 0 is for 'a', slot 25 for 'z'.
- `for (char c : word) key[c - 'a']++;`: for each letter, adds 1 to its slot. `c - 'a'` turns 'a' into 0, 'b' into 1, and so on.
- `auto [it, isNew] = groupOf.try_emplace(move(key), (int)result.size());`: if this key is new, store it with value `result.size()`, which is where its group is about to be created. Either way, `it` points to the entry and `isNew` tells us whether it was just added.
- `if (isNew) result.emplace_back();`: first word with this key, so add a new empty group at the end of `result`.
- `result[it->second].push_back(move(word));`: `it->second` is the group's index. Move the word into that group without copying.
- `}`: closes the loop.
- `return result;`: the groups are already in place, so we just return them.
- `}`: closes the function.
- `};`: closes the class.

## 8. Dry run (`["eat", "tea", "tan", "ate", "nat", "bat"]`)
Only non-zero counts are shown inside each key.

| word | key (letter counts) | New? | groupOf after | result after |
|------|---------------------|------|---------------|--------------|
| eat | a1 e1 t1 | yes | {a1e1t1: 0} | [[eat]] |
| tea | a1 e1 t1 | no | same | [[eat, tea]] |
| tan | a1 n1 t1 | yes | {a1e1t1: 0, a1n1t1: 1} | [[eat, tea], [tan]] |
| ate | a1 e1 t1 | no | same | [[eat, tea, ate], [tan]] |
| nat | a1 n1 t1 | no | same | [[eat, tea, ate], [tan, nat]] |
| bat | a1 b1 t1 | yes | adds a1b1t1: 2 | [[eat, tea, ate], [tan, nat], [bat]] |

Result: `[[eat, tea, ate], [tan, nat], [bat]]`. As a bonus, groups come out in the order their first word appeared.

## 9. Time and space complexity
Let `n` = number of words and `k` = length of the longest word.

| Approach | Time | Extra space |
|----------|------|-------------|
| Compare every pair (brute force) | O(n² × k) | O(n) |
| Sorted-letter key | O(n × k log k) | O(n × k) |
| Letter-count key + index map (our code) | O(n × k) | O(n × k) for the answer, plus one key and one int per group |

The answer itself has to hold every word, so O(n × k) is unavoidable. What we cut is everything on top of it: no group lists inside the map, no final copying, and no over-sized hash table.

## 10. Tricky parts
- **Read the index before the vector changes.** We store `result.size()` as the new group's index *before* `emplace_back()` adds it. That's correct because the new group lands exactly at that position.
- **Counts fit in a `char` here.** LeetCode limits each word to 100 letters, and a `char` can hold up to 127. For much longer words, use a key built from `int` counts with separators, like "1#0#0#...".
- **The key isn't readable text.** It holds raw byte values (0, 1, 2...), not the characters '0', '1', '2'. That's fine, because we only compare and hash it.
- **Moved-from words are empty.** After `move(word)`, `strs[i]` is left empty. That's allowed because the function doesn't use `strs` again.
- **Empty string** is a valid word. Its key is 26 zeros and it forms its own group.

## 11. Common mistakes
- Calling `emplace_back()` first and then storing `result.size()` as the index, which points one past the new group.
- Using `int count[26]` as the map key. Plain arrays can't be hashed by `unordered_map`, which is why we use a `string`.
- Forgetting `move` and copying every word. It still works, just slower and heavier.
- Reserving far more than needed (like `strs.size() * 2`), which wastes memory for no real speed gain.
- Using `map` instead of `unordered_map`. It works but adds an O(log n) factor per lookup.

## 12. Pattern
**Group by canonical key.** Whenever items should be grouped by "sameness" under some rule, invent a key that is identical for items in the same group, then use a hash map from key to list.

Related problems: 242. Valid Anagram (the comparison this builds on), 249. Group Shifted Strings, 290. Word Pattern, 1. Two Sum (hash map lookup), 2273. Find Resultant Array After Removing Anagrams.

## 13. Memory trick
**"Fill the 26-box tally card, look up the pigeonhole number, drop the word in."**

Picture the post office sorting room. Every word fills in a little card with 26 boxes, one tally stroke per letter (eat → a, e, t). The clerk checks a small register: "this card → pigeonhole 0". If the card is new, the clerk opens the next empty pigeonhole and writes its number in the register. The word goes straight into its pigeonhole. At closing time, the pigeonholes are already the answer.

## 14. Interview takeaway
How to talk through it out loud:
- **Restate and confirm:** "I need to group words that are anagrams. Any order is fine? Only lowercase letters? How long can each word be?" The last question decides whether counts fit in a `char`.
- **Give the brute force:** "I could compare every pair with an anagram check. That's O(n² × k), which is too slow for 10,000 words."
- **Spot the waste:** "Each word is compared with many others, but anagrams share something I can compute alone: a signature."
- **Give the first improvement:** "The sorted word works as a key in a hash map. That's O(n × k log k)."
- **Give the best version:** "A 26-slot letter-count key is O(k) to build, so the whole thing is O(n × k). To save memory, the map stores only each group's index and the words go straight into the answer, moved rather than copied."
- **Edge cases:** empty string, single word, all words anagrams of each other, no anagrams at all.
- **What interviewers look for:** the jump from "compare pairs" to "compute a signature and bucket", then knowing that counting beats sorting for a small alphabet, and finally caring about memory, not just time. Showing all three steps proves you can keep improving a solution.
