# 128. Longest Consecutive Sequence (Medium)

## 1. Problem in simple words
You get a list of whole numbers in any order, maybe with repeats. Find the longest run of numbers that follow one another with no gap, like `4, 5, 6, 7`. The run doesn't need to be next to each other in the list, it only needs the values. Return the length of the longest run. The list has 0 to 100,000 numbers, each between -10⁹ and 10⁹. The problem says the algorithm **must run in O(n) time**, and LeetCode checks this: a sorting solution passes the tests but is marked "Restrictions Failed".

## 2. Example
- `nums = [100, 4, 200, 1, 3, 2]` → `4` (the run is `1, 2, 3, 4`)
- `nums = [0, 3, 7, 2, 5, 8, 4, 6, 0, 1]` → `9` (`0` to `8`)
- `nums = [1, 0, 1, 2]` → `3` (`0, 1, 2`; the repeated 1 doesn't break it)

## 3. Brute force
For each number `x`, check whether `x + 1` is in the list, then `x + 2`, and so on, by searching the whole list each time. Count how far you get.

Steps:
- For each `x` in `nums`:
  - `len = 1`.
  - While `x + len` is somewhere in `nums` (search the list), `len++`.
  - Keep the biggest `len`.

```cpp
int best = 0;
for (int x : nums) {
    int len = 1;
    while (find(nums.begin(), nums.end(), x + len) != nums.end()) len++;
    best = max(best, len);
}
return best;
```
- `int best = 0;`: longest run found so far (0 for an empty list).
- `for (int x : nums) {`: try each number as the start of a run.
- `int len = 1;`: the run has at least `x` itself.
- `while (find(nums.begin(), nums.end(), x + len) != nums.end()) len++;`: search the whole list for the next value; if found, the run grows. `find` returns `nums.end()` when the value isn't there.
- `best = max(best, len);`: keep the longest.
- `}`: end of the loop.
- `return best;`: the answer.

**Why it's slow:** each run step searches the whole list (n steps), a run can be up to n long, and we start from every number. That's O(n³) in the worst case, hopeless for 100,000 numbers.

**The "obvious" fix that LeetCode rejects:** sort, then walk once, counting neighbours that differ by 1. It's O(n log n), passes every test, but fails the O(n) rule. This repo's first version did exactly that and got "Restrictions Failed".

Analogy: you're arranging a shuffled deck of numbered cards. For each card you search the whole messy pile for the next number, then the next, starting over for every card.

## 4. Optimized logic
Two ideas together give O(n):

**Idea 1: a hash set makes "is this number in the list?" instant (O(1) on average).** Put every number in a set once, then any lookup is one quick check instead of a search.

**Idea 2: only start counting at the beginning of a run.** A number `x` begins a run only if `x - 1` is **not** in the set. For every such `x`, count upward `x + 1, x + 2, …` while they're in the set. Numbers in the middle of a run are skipped as starting points, so each number is visited by exactly one count. Total work: about n inserts plus about 2n lookups, which is O(n).

**Why our own hash set instead of `unordered_set`:** `std::unordered_set` stores each number in its own heap node and jumps through linked lists, so for 100,000 numbers it's slow (often 40–80 ms) and memory-heavy. We build a tiny "open addressing" set instead: one flat `vector<int>`, at least twice as big as n, where each number sits directly in a slot. If its slot is taken by another number, we look at the next slot (linear probing). This runs in about 12 ms (beats ~99.7%) with ~66 MB (beats ~92%).

**Why loop over the table, not over `nums`:** if `nums` has 50,000 copies of `1` plus `2 … 50,000`, looping over `nums` would count the long run from `1` 50,000 times, which is O(n²). The table holds each distinct value once, so each run is counted once.

Steps:
- If the list is empty, return 0.
- Make a table of size `2^bits ≥ 2n`, every slot `EMPTY`.
- Insert every number (duplicates land on the same slot).
- For every filled slot `x`: if `x - 1` is in the table, skip. Otherwise count `x, x + 1, x + 2, …` and keep the best length.

Analogy: a school hall with numbered seats. Everyone sits in "their" seat (or the next free one). Then the teacher asks: "If the person with the number one less than yours is here, sit down. Everyone still standing, count how many of the next numbers are present." Only the first person of each group counts, and nobody is counted twice.

## 5. Key concepts
- **Hash set membership:** a set answers "is `v` here?" in O(1) on average by computing where `v` should be stored, instead of searching. Analogy: a library catalogue tells you the shelf directly; you don't walk every aisle.
- **Start-of-run trick:** only numbers with no left neighbour (`x - 1` missing) start counting. This is what turns O(n²) into O(n), because each number belongs to exactly one run and is counted once. Analogy: only the first person in a queue counts the queue.
- **Open addressing with linear probing:** all values live in one array. A collision (slot already used by another value) is solved by trying the next slot. Keeping the table at most half full keeps these walks very short. Analogy: if your parking spot is taken, take the next free one along the row.
- **Multiplicative hashing (`x * 2654435761u`, top bits):** multiplying by a big odd number scrambles the bits; the top bits depend on every bit of `x`, so patterned inputs (all even, all multiples of 1024) still spread over the table. Using the low bits instead would put all multiples of 1024 in the same few slots.
- **Power-of-two table + `& mask`:** with size `2^bits`, `i & mask` wraps an index around, faster than `%`.
- **Sentinel value `INT_MIN`:** marks empty slots. It's safe because no input value can be that small (values are ≥ -10⁹).
- **`unsigned` arithmetic:** signed overflow is undefined behaviour in C++; unsigned overflow simply wraps around, which is exactly what a hash wants.
- **Overflow care for `x - 1` and `x + len`:** values are within ±10⁹, so `x - 1 ≥ -10⁹ - 1` and `x + len ≤ 10⁹ + 1` both fit in an `int` (limit ≈ ±2.1 × 10⁹).
- **Lambda with `[&]`:** a small local function that can read the variables around it by reference.

## 6. Code
```cpp
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        const int n = nums.size();
        if (n == 0) return 0;                        // no numbers, no streak
        int bits = 1;
        while ((1 << bits) < 2 * n) bits++;          // table at least twice as big as n: few collisions
        const int mask = (1 << bits) - 1;
        const int EMPTY = INT_MIN;                   // never a real value (values are >= -10^9)
        vector<int> table(mask + 1, EMPTY);          // our own hash set: one flat array, no heap nodes
        auto slot = [&](int x) {                     // where x would live in the table
            int i = (int)(((unsigned)x * 2654435761u) >> (32 - bits));  // multiply, keep the top bits
            while (table[i] != EMPTY && table[i] != x) i = (i + 1) & mask;  // taken by another value: try the next
            return i;
        };
        for (int x : nums) table[slot(x)] = x;       // insert; a repeat lands on its own slot again
        int best = 0;
        for (int x : table) {                        // each distinct value exactly once
            if (x == EMPTY || table[slot(x - 1)] == x - 1) continue;  // empty slot, or x is not a run start
            int len = 1;
            while (table[slot(x + len)] == x + len) len++;  // walk the run upward
            if (len > best) best = len;
        }
        return best;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable from outside.
- `int longestConsecutive(vector<int>& nums) {`: takes the list by reference (`&`), so nothing is copied, and returns the longest run's length. We only read `nums`; we never change it.
- `const int n = nums.size();`: how many numbers there are, stored once as an `int`.
- `if (n == 0) return 0;                        // no numbers, no streak`: an empty list has no run.
- `int bits = 1;`: `bits` will decide the table size: the table has `2^bits` slots.
- `while ((1 << bits) < 2 * n) bits++;          // table at least twice as big as n: few collisions`: `1 << bits` is `2^bits`. Grow it until it is at least `2n`, so the table is at most half full and lookups rarely have to walk. For n = 100,000 this gives 2^18 = 262,144 slots.
- `const int mask = (1 << bits) - 1;`: `2^bits - 1` is a number whose bits are all 1s (like `0b111…1`). `i & mask` is a fast way to wrap an index back to 0 at the end of the table, like `% size` but cheaper.
- `const int EMPTY = INT_MIN;                   // never a real value (values are >= -10^9)`: a marker for "nothing here". `INT_MIN` is about -2.1 × 10⁹, smaller than any allowed number, so it can never be confused with a real value.
- `vector<int> table(mask + 1, EMPTY);          // our own hash set: one flat array, no heap nodes`: the hash set itself: `2^bits` ints, all starting empty. One block of memory, so it is fast to fill and fast to read.
- `auto slot = [&](int x) {                     // where x would live in the table`: a small helper (a lambda). `[&]` lets it use `table`, `bits` and `mask` from outside. It returns the slot where `x` is stored, or the empty slot where it would go.
- `int i = (int)(((unsigned)x * 2654435761u) >> (32 - bits));  // multiply, keep the top bits`: the hash. Turn `x` into `unsigned` so overflow just wraps around (no undefined behaviour), multiply by a big odd constant (2654435761 ≈ 2³² / golden ratio, called Knuth's multiplicative hash), and keep the top `bits` bits. The top bits mix every bit of `x`, so even numbers like 1024, 2048, 3072 spread out.
- `while (table[i] != EMPTY && table[i] != x) i = (i + 1) & mask;  // taken by another value: try the next`: linear probing. If the slot holds a different number, step to the next slot (wrapping at the end) until we find `x` itself or an empty slot. Because the table is at most half full, this is usually 0 or 1 step.
- `return i;`: either the slot holding `x`, or the empty slot where `x` belongs.
- `};`: end of the helper.
- `for (int x : nums) table[slot(x)] = x;       // insert; a repeat lands on its own slot again`: put every number in the set. A duplicate finds its own copy in `slot` and just writes the same value again, so each distinct value is stored once.
- `int best = 0;`: longest run found so far.
- `for (int x : table) {                        // each distinct value exactly once`: walk the table, not `nums`. Every distinct value appears exactly once here, so a value repeated 50,000 times in `nums` is still handled once.
- `if (x == EMPTY || table[slot(x - 1)] == x - 1) continue;  // empty slot, or x is not a run start`: skip empty slots. Also skip `x` if `x - 1` is in the set: then `x` is in the middle of a run, and that run will be counted from its real start. `x - 1` is at least -10⁹ - 1, which fits in an `int`.
- `int len = 1;`: `x` starts a run of at least 1.
- `while (table[slot(x + len)] == x + len) len++;  // walk the run upward`: check `x + 1`, `x + 2`, … while they are in the set. `x + len` is at most 10⁹ + 1, which still fits in an `int`.
- `if (len > best) best = len;`: remember the longest run.
- `}`: end of the loop.
- `return best;`: the answer.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`nums = [100, 4, 200, 1, 3, 2]`)
n = 6, so the table needs ≥ 12 slots: `bits = 4`, 16 slots. After inserting, the table holds {100, 4, 200, 1, 3, 2} in some slots (the exact slots don't matter for the answer). Now walk the filled slots (the order is the table's, shown here in one possible order):

| x | x - 1 in set? | Start of run? | Count upward | len | best |
|---|---|---|---|---|---|
| 4 | 3 yes | no, skip | | | 0 |
| 1 | 0 no | yes | 2 yes, 3 yes, 4 yes, 5 no | 4 | 4 |
| 200 | 199 no | yes | 201 no | 1 | 4 |
| 3 | 2 yes | no, skip | | | 4 |
| 100 | 99 no | yes | 101 no | 1 | 4 |
| 2 | 1 yes | no, skip | | | 4 |

Answer: `4`. Only 3 numbers started a count, and the long run 1→4 was walked once.

Duplicate check with `[1, 0, 1, 2]`: the table holds {0, 1, 2} (the second 1 lands on the first 1's slot). Only `0` starts a run (−1 missing): 1 yes, 2 yes, 3 no → `3`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (search for each next value) | O(n³) | O(1) | for each start, each step searches the list |
| Sort + walk | O(n log n) | O(log n) | sort dominates; **rejected by LeetCode's O(n) rule** |
| `unordered_set` + start-of-run | O(n) average | O(n) | correct, but heap nodes make it slow and heavy |
| Flat hash table + start-of-run (ours) | O(n) average | O(n) | ~n inserts and ~2n lookups, each usually one array read |

Our table has at most `4n` ints (it's the smallest power of two ≥ 2n), so for n = 100,000 it's 262,144 ints ≈ 1 MB, far less than `unordered_set`'s nodes.

## 10. Tricky parts
- **Duplicates:** they must not break or grow a run, and they must not make you recount a run. Inserting into a set removes them, and looping over the table (not `nums`) counts each value once.
- **Empty list:** return 0.
- **Negative numbers:** they hash and compare like any other number.
- **Only start at run beginnings:** without the `x - 1` check the loop is O(n²) on input like `1 … 100,000`.
- **The sentinel must be impossible as input:** `INT_MIN` works because values are ≥ -10⁹. `0` or `-1` would be wrong.
- **Table must never be full:** linear probing loops forever on a full table. Size ≥ 2n guarantees free slots.

## 11. Common mistakes
- Sorting and calling it done: correct answers, but "Restrictions Failed" on LeetCode because it's O(n log n).
- Looping over `nums` instead of the set, which recounts runs for repeated start values and becomes O(n²).
- Counting from every number instead of only run starts.
- Hashing with `x & mask` (low bits only): inputs like multiples of 1024 all collide and the table crawls.
- Using `0` as the empty marker, which breaks when `0` is in the input.
- Letting `x + len` or `x - 1` overflow: fine here because of the ±10⁹ limit, but check it when limits change.

## 12. Pattern
**Hash set + "only start at the beginning of a run".** Use a set for instant membership, and begin work only at elements that have no predecessor, so every element is processed once.

Other problems that use it:
- 217. Contains Duplicate (hash set membership)
- 1. Two Sum (hash map lookup instead of searching)
- 349. Intersection of Two Arrays (set membership)
- 2501. Longest Square Streak in an Array (same start-of-chain idea with `x*x`)
- 298. Binary Tree Longest Consecutive Sequence (same "consecutive" idea on a tree)

## 13. Memory trick
**"Seat everyone, then only the first in line counts."**

Picture a hall with numbered seats. Each number takes its seat (or the next empty one). Then everyone whose number-minus-one is also in the hall sits down quietly. The people still standing are the heads of their lines; each walks along counting "next number here? next one?" and stops at the first gap. The longest walk is the answer, and nobody was counted twice.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Longest run of consecutive values, order in the list doesn't matter, duplicates allowed, must be O(n). Can the list be empty? What's the value range?"
2. **Brute force first:** "For each number, repeatedly search for the next value. Up to O(n³)."
3. **Spot the waste:** "All the time goes into searching. A hash set makes each search O(1)."
4. **Mention sorting, then reject it:** "Sorting and walking once is O(n log n). It's simple and works, but the problem asks for O(n)."
5. **The O(n) idea:** "Put everything in a set. Only start counting from `x` when `x - 1` isn't in the set. Each number is counted in exactly one run, so it's O(n) average."
6. **Performance detail (bonus points):** "`unordered_set` has heavy nodes. For speed I'd use a flat open-addressing table at least twice the size of n, with a multiplicative hash, and iterate the table so duplicates don't cause recounting."
7. **Edge cases:** empty list, all the same number, negatives, many copies of a run start, values near ±10⁹.
8. **What interviewers look for:** the start-of-run insight (that's what makes it O(n)), correct handling of duplicates, and knowing why sorting doesn't meet the requirement.
