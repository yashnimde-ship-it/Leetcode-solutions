# 347. Top K Frequent Elements (Medium)

## 1. Problem in simple words
You get a list of numbers `nums` and a number `k`. Return the `k` numbers that appear **most often**. The answer can be in any order, and LeetCode promises the answer is unique (no ties at the cut-off point).

## 2. Example
- `nums = [1, 1, 1, 2, 2, 3]`, `k = 2` → `[1, 2]`. 1 appears 3 times, 2 appears 2 times, 3 appears once. The top two are 1 and 2.
- `nums = [1]`, `k = 1` → `[1]`.
- `nums = [1, 2, 1, 2, 1, 2, 3, 1, 3, 2]`, `k = 2` → `[1, 2]`. 1 and 2 appear 4 times each, 3 appears twice.

## 3. Brute force
Idea: count how often each number appears, then sort the numbers by their count from highest to lowest, and take the first `k`.

Steps:
- Count each number with a hash map.
- Copy the (number, count) pairs into a list.
- Sort the list by count, highest first.
- Take the first `k` numbers.

```cpp
unordered_map<int, int> freq;
for (int x : nums) freq[x]++;
vector<pair<int, int>> items(freq.begin(), freq.end());
sort(items.begin(), items.end(),
     [](auto& a, auto& b) { return a.second > b.second; });
vector<int> result;
for (int i = 0; i < k; i++) result.push_back(items[i].first);
return result;
```
- `unordered_map<int, int> freq;`: maps each number to how many times it appears.
- `for (int x : nums) freq[x]++;`: adds 1 to the count of each number we see.
- `vector<pair<int, int>> items(freq.begin(), freq.end());`: copies all (number, count) pairs into a list so we can sort them.
- `sort(..., [](auto& a, auto& b) { return a.second > b.second; });`: sorts with a custom rule (a lambda): put the pair with the bigger count (`.second`) first.
- `for (int i = 0; i < k; i++) result.push_back(items[i].first);`: takes the numbers (`.first`) of the top `k` pairs.
- `return result;`: the answer.

This is correct, but sorting all `m` distinct numbers costs O(m log m), which is O(n log n) in the worst case. The problem's follow-up asks for better than O(n log n).

**Why it's slower than needed:** we fully rank every number, even though we only need the top `k`.

Analogy: to find the top 3 scorers in a college, you don't need to rank all 5,000 students from first to last. You only need to know who's at the top.

## 4. Optimized logic (quickselect)
Count first, then **pick the top k without fully sorting.**

Steps:
- Count each number with a hash map.
- Copy the (count, number) pairs into a list. This list is small: one entry per *distinct* number.
- Use `nth_element` to rearrange that list so the `k` pairs with the biggest counts sit in the first `k` slots (in no particular order among themselves).
- Read the numbers out of those first `k` slots.

`nth_element` uses a "quickselect" idea: it partitions the list around a pivot, like quicksort, but then only keeps working on the side that contains position `k`. On average that's linear time.

Why not bucket sort? Bucket sort is also O(n), but it creates `n + 1` separate little lists (one per possible count), most of them empty. On LeetCode that costs a lot of memory and time for allocations. `nth_element` works inside one compact list of distinct numbers, so it's lighter and, in practice, faster.

Analogy: picking the top 3 scorers from a class. You don't need to rank all 60 students. You pick a middle score, send everyone above it to the left side of the room and below it to the right, and keep splitting only the group where the 3rd place falls. Soon the top 3 are standing together on the left.

## 5. Key concepts
- **Frequency map (`unordered_map<int, int>`):** stores "number → how many times". It helps because counting everything takes one pass with O(1) updates. Analogy: a tally sheet with a stroke next to each name every time it's called.
- **Pairs as (count, number):** putting the count first means the default comparison of pairs compares counts first. It helps because `greater<>()` then orders by count without writing a custom comparison.
- **Quickselect (`nth_element`):** rearranges a list so the element that would be at position `p` in sorted order is exactly at `p`, everything before it is "at least as big" (with `greater<>()`), and everything after is "at most as big". It runs in O(m) on average for a list of size `m`. It helps because we only need the top `k` as a set, not a full ranking. Analogy: splitting a crowd around a cut-off instead of lining everyone up from first to last.
- **`greater<>()`:** tells `nth_element` to treat bigger as "first", so the largest counts move to the front.
- **Exact sizing:** `items.reserve(freq.size())` books exactly one slot per distinct number, and `vector<int> result(k)` makes exactly `k` slots. Nothing is over-reserved. We deliberately don't reserve the hash map: with many repeats, reserving one slot per element wastes memory.
- **Time vs memory trade-off:** reserving the map up front can make counting a little faster, but costs memory when there are few distinct numbers. We chose the lighter option.
- **Alternatives:** bucket sort (O(n) but heavy), or a min-heap of size `k` (O(n log k), good for streaming data).

## 6. Code
```cpp
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;                   // number -> how many times
        for (int x : nums) freq[x]++;
        vector<pair<int, int>> items;                   // (count, number)
        items.reserve(freq.size());
        for (auto& [num, count] : freq) items.push_back({count, num});
        nth_element(items.begin(), items.begin() + (k - 1), items.end(),
                    greater<>());                       // top k counts move to the front
        vector<int> result(k);
        for (int i = 0; i < k; i++) result[i] = items[i].second;
        return result;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer in a class called `Solution`.
- `public:`: makes the function usable from outside the class, so LeetCode can call it.
- `vector<int> topKFrequent(vector<int>& nums, int k) {`: takes the list by reference (no copy) and `k`, and returns `k` numbers.
- `unordered_map<int, int> freq;`: an empty tally sheet: number → count.
- `for (int x : nums) freq[x]++;`: adds 1 to each number's count. If `x` is new, the map creates it with 0 first, then adds 1.
- `vector<pair<int, int>> items;`: an empty list that will hold (count, number) pairs.
- `items.reserve(freq.size());`: books exactly one slot per distinct number.
- `for (auto& [num, count] : freq) items.push_back({count, num});`: copies every map entry into the list, count first.
- `nth_element(items.begin(), items.begin() + (k - 1), items.end(),`: rearranges the whole list so position `k - 1` holds the k-th biggest count...
- `greater<>());`: ...where "biggest first" is the ordering. After this, the first `k` pairs are exactly the `k` most frequent numbers.
- `vector<int> result(k);`: makes the answer list with exactly `k` slots.
- `for (int i = 0; i < k; i++) result[i] = items[i].second;`: copies the number (`.second`) from each of the first `k` pairs.
- `return result;`: gives back the top `k` numbers.
- `}`: closes the function.
- `};`: closes the class.

## 8. Dry run (`nums = [1, 1, 1, 2, 2, 3]`, `k = 2`)
**Counting:** freq = {1: 3, 2: 2, 3: 1}

**items (count, number)**, in whatever order the map gives: `[(1, 3), (2, 2), (3, 1)]`

**nth_element** with `k - 1 = 1` and `greater<>()`: it rearranges the list so position 1 holds the 2nd biggest count and position 0 holds something at least as big. One possible result: `[(3, 1), (2, 2), (1, 3)]`.

| Position | Pair | In the top k? |
|----------|------|---------------|
| 0 | (3, 1) | yes |
| 1 | (2, 2) | yes |
| 2 | (1, 3) | no |

**Reading out:** result = [1, 2]. Answer: `[1, 2]`.

## 9. Time and space complexity
Let `n` = length of `nums` and `m` = number of distinct values (`m ≤ n`).

| Approach | Time | Extra space |
|----------|------|-------------|
| Count + sort all (brute force) | O(n + m log m) | O(m) |
| Count + min-heap of size k | O(n + m log k) | O(m + k) |
| Count + bucket sort | O(n) | O(n), many small lists |
| Count + quickselect (our code) | O(n + m) average | O(m) |

`nth_element` in C++ is average linear time, and the standard library guards against the rare bad case, so it stays fast in practice.

## 10. Tricky parts
- **`k - 1`, not `k`.** Position `k - 1` is the k-th slot (counting from 0). Passing `items.begin() + k` would go one too far, and when `k` equals the number of distinct values it would point past the end.
- **The top k are not sorted among themselves.** That's fine, because LeetCode accepts any order.
- **Count must come first in the pair.** If you store (number, count), `greater<>()` would pick the biggest numbers, not the most frequent ones.
- **Negative numbers** are fine, because they're just values stored in the pairs.

## 11. Common mistakes
- Storing pairs as (number, count) and getting the largest numbers instead of the most frequent.
- Using `items.begin() + k` instead of `items.begin() + (k - 1)`.
- Forgetting `greater<>()`, which moves the *least* frequent numbers to the front.
- Fully sorting `items` with `sort` when only the top `k` are needed. It works, but does extra work.
- Building `n + 1` buckets "because it's O(n)" without noticing the memory cost.

## 12. Pattern
**Count, then select the top k.** Whenever a problem says "most frequent", "top k" or "k largest/smallest", think: frequency map first, then quickselect (`nth_element`) for a one-off answer, a heap of size `k` for streaming data, or bucket sort when the value range is tiny.

Related problems: 215. Kth Largest Element in an Array (quickselect), 692. Top K Frequent Words, 451. Sort Characters By Frequency, 973. K Closest Points to Origin, 1636. Sort Array by Increasing Frequency.

## 13. Memory trick
**"Tally, then split the crowd at the k-th place."**

Picture sports day. First, the teacher makes a tally of medals for each student. Then, instead of lining all students up from first to last, the teacher shouts "everyone with more medals than Riya, go left!" and keeps splitting just the group where the k-th place falls. In a few rounds, the top `k` are standing together on the left. Nobody else had to be ranked.

## 14. Interview takeaway
How to talk through it out loud:
- **Restate and confirm:** "Return the k most frequent values, any order. Is the answer guaranteed unique, so no ties at the boundary? Is k always valid?"
- **Give the brute force:** "Count with a hash map, then sort the distinct numbers by count and take k. That's O(n + m log m)."
- **Spot the waste:** "Sorting ranks every number fully, but I only need the top k, in any order."
- **Give the improvement:** "After counting, I put (count, number) pairs in a list and use nth_element, which is quickselect. That's O(n) on average with O(m) extra space."
- **Compare alternatives:** "Bucket sort is also O(n) but builds n + 1 lists, so it's heavier on memory. A size-k min-heap is O(n log k) and is better if numbers arrive as a stream."
- **Edge cases:** k equals the number of distinct elements, all elements the same, negative numbers.
- **What interviewers look for:** knowing more than one way to get the top k and choosing based on time, memory and how the data arrives. Mentioning that `nth_element` exists in the C++ standard library shows practical experience.
