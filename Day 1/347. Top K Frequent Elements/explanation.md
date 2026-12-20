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

## 4. Optimized logic (bucket sort)
A count can never be more than `n` (the length of the list). So make `n + 1` buckets, where bucket `c` holds every number that appears exactly `c` times.

Steps:
- Count each number with a hash map.
- Put each number into the bucket for its count.
- Walk the buckets from the highest count down to 1, collecting numbers until we have `k`.

Analogy: a school sports day with podium steps numbered 1 to `n`. Each student stands on the step equal to the number of medals they won. To find the top `k` medal winners, you start at the highest step and walk down, picking students until you have `k`. No sorting needed, because the steps are already in order.

## 5. Key concepts
- **Frequency map (`unordered_map<int, int>`):** stores "number → how many times". It helps because counting everything takes one pass with O(1) updates. Analogy: a tally sheet where you put a stroke next to each name every time it's called.
- **`reserve()`:** `freq.reserve(nums.size() * 2)` books enough room in the map up front, and `result.reserve(k)` books exactly `k` slots in the answer. It helps because neither has to grow and copy itself halfway through. Analogy: booking the full hall for sports day in advance instead of shifting rooms as more students turn up.
- **Bucket sort:** when the possible values (here, counts from 1 to `n`) are limited, you can place items directly in slots for each value instead of comparing them. It helps because it avoids the O(n log n) cost of comparison sorting. Analogy: sorting coins by dropping each into a ₹1, ₹2, ₹5 or ₹10 tray, rather than comparing coins with each other.
- **Index = count:** using the count itself as the bucket position (`buckets[count]`) is what makes placement O(1).
- **Return as soon as we have k:** the moment the answer holds `k` numbers, we `return` it directly from inside both loops. It helps because no more buckets are visited, and the code needs no extra "have we finished?" check in the outer loop.
- **Alternative: min-heap of size k.** Keep a `priority_queue` of at most `k` items, kicking out the smallest count whenever it grows past `k`. That's O(n log k), handy when `k` is small or data streams in.

## 6. Code
```cpp
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        freq.reserve(nums.size() * 2);
        for (int x : nums) freq[x]++;
        int n = nums.size();
        vector<vector<int>> buckets(n + 1);
        for (auto& [num, count] : freq) buckets[count].push_back(num);
        vector<int> result;
        result.reserve(k);
        for (int c = n; c >= 1; c--) {
            for (int num : buckets[c]) {
                result.push_back(num);
                if ((int)result.size() == k) return result;
            }
        }
        return result;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer in a class called `Solution`.
- `public:`: makes the function usable from outside the class, so LeetCode can call it.
- `vector<int> topKFrequent(vector<int>& nums, int k) {`: takes the list by reference (no copy) and `k`, and returns a list of `k` numbers.
- `unordered_map<int, int> freq;`: an empty tally sheet: number → count.
- `freq.reserve(nums.size() * 2);`: books space so the map never rehashes while counting.
- `for (int x : nums) freq[x]++;`: adds 1 to each number's count. If `x` is new, the map creates it with 0 first, then adds 1.
- `int n = nums.size();`: stores the list length. No count can be bigger than this.
- `vector<vector<int>> buckets(n + 1);`: makes `n + 1` empty lists, numbered 0 to `n`. We need `n + 1` so that index `n` exists (a number could appear `n` times).
- `for (auto& [num, count] : freq) buckets[count].push_back(num);`: goes through each map entry, unpacking it into `num` and `count`, and drops the number into the bucket matching its count.
- `vector<int> result;`: the answer, empty for now.
- `result.reserve(k);`: we know the answer will hold exactly `k` numbers, so we book that many slots.
- `for (int c = n; c >= 1; c--) {`: walks the buckets from the highest count down to 1.
- `for (int num : buckets[c]) {`: goes through every number in this bucket.
- `result.push_back(num);`: adds it to the answer.
- `if ((int)result.size() == k) return result;`: as soon as we have `k` numbers, we're done, so return immediately. `(int)` avoids a signed/unsigned warning.
- `}`: closes the inner loop.
- `}`: closes the outer loop.
- `return result;`: a safety return. LeetCode guarantees `k` is valid, so the early return always fires first, but C++ needs every path to return something.
- `}`: closes the function.
- `};`: closes the class.

## 8. Dry run (`nums = [1, 1, 1, 2, 2, 3]`, `k = 2`)
**Counting:** freq = {1: 3, 2: 2, 3: 1}

**Buckets** (n = 6, so indexes 0 to 6):
| Index (count) | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---------------|---|---|---|---|---|---|---|
| Numbers | — | [3] | [2] | [1] | — | — | — |

**Collecting from the top:**
| c | bucket | result after |
|---|--------|-------------|
| 6 | [] | [] |
| 5 | [] | [] |
| 4 | [] | [] |
| 3 | [1] | [1] |
| 2 | [2] | [1, 2] → size equals k, return now |

Bucket 1 (holding 3) is never visited. Answer: `[1, 2]`.

## 9. Time and space complexity
Let `n` = length of `nums`.

| Approach | Time | Extra space |
|----------|------|-------------|
| Count + sort all (brute force) | O(n log n) | O(n) |
| Count + min-heap of size k | O(n log k) | O(n + k) |
| Count + bucket sort (our code) | O(n) | O(n) |

Bucket sort is O(n) because counting is one pass, placing is one pass over distinct numbers, and walking the buckets is at most `n + 1` steps.

## 10. Tricky parts
- **Bucket size is `n + 1`, not `n`.** If every element is the same number, its count is `n`, so index `n` must exist.
- **Return from inside the inner loop.** A bucket can hold several numbers, so the size check must sit right after each `push_back`, not only once per bucket.
- **The last `return result;` normally never runs.** It's there because C++ requires every path to return a value.
- **Bucket 0 is never used.** Every number in the map appears at least once, which is why the loop stops at `c >= 1`.
- **Negative numbers** are fine, because they're stored as values in buckets, never used as indexes.

## 11. Common mistakes
- Making `buckets(n)` instead of `buckets(n + 1)`, which crashes when one number fills the whole list.
- Returning the counts instead of the numbers.
- Checking `result.size() == k` only after a whole bucket, which can return more than `k` numbers.
- Using a max-heap of all elements and popping `k` times. It works, but it's O(n + k log n), not the best you can do.
- With a min-heap, comparing by the number instead of its count.

## 12. Pattern
**Count, then bucket by count (or heap for top-k).** Whenever a problem says "most frequent", "top k" or "k largest/smallest", think: frequency map first, then bucket sort if the range is small, or a heap of size `k` otherwise.

Related problems: 692. Top K Frequent Words, 451. Sort Characters By Frequency, 215. Kth Largest Element in an Array, 973. K Closest Points to Origin, 1636. Sort Array by Increasing Frequency.

## 13. Memory trick
**"Tally, then stand on your step, then pick from the top."**

Picture sports day. First, the teacher makes a tally of medals for each student (the frequency map). Then each student climbs onto the podium step with their medal count written on it (the buckets). Finally, you walk down from the tallest step and tap students on the shoulder until you've picked `k` of them. No one ever had to be compared with anyone else.

## 14. Interview takeaway
How to talk through it out loud:
- **Restate and confirm:** "Return the k most frequent values, any order. Is the answer guaranteed unique, so no ties at the boundary? Is k always valid?"
- **Give the brute force:** "Count with a hash map, then sort the distinct numbers by count and take k. That's O(n log n)."
- **Spot the waste:** "Sorting ranks every number fully, but I only need the top k. Also, counts are bounded by n, which is a hint."
- **Give the improvement:** "Since counts go from 1 to n, I can bucket sort: bucket[c] holds numbers seen c times, then walk from the top. That's O(n) time and O(n) space."
- **Mention the heap option:** "If the data were a stream or k were tiny, a min-heap of size k gives O(n log k) and only O(k) extra beyond the counts."
- **Edge cases:** k equals the number of distinct elements, all elements the same, negative numbers.
- **What interviewers look for:** noticing that bounded counts allow bucket sort (beating O(n log n)), and being able to compare it with the heap approach. Explaining when you'd pick each one shows maturity.
