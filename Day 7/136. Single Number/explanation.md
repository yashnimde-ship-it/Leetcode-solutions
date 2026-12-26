# 136. Single Number (Easy)

## 1. Problem in simple words
You get a list of whole numbers. Every number shows up **exactly twice**, except one number that shows up **only once**. Find that lonely number. The catch: do it in one pass and with almost no extra memory.

## 2. Example
- `nums = [2, 2, 1]` → `1`
- `nums = [4, 1, 2, 1, 2]` → `4`
- `nums = [1]` → `1`

## 3. Brute force
For each number, count how many times it appears in the whole list. The one with count 1 is the answer.

Steps:
- Take the number at position `i`.
- Walk through the whole list and count how many times it appears.
- If the count is 1, return it.

```cpp
for (int i = 0; i < nums.size(); i++) {
    int cnt = 0;
    for (int j = 0; j < nums.size(); j++)
        if (nums[j] == nums[i]) cnt++;
    if (cnt == 1) return nums[i];
}
return -1;
```
- `for (int i = 0; i < nums.size(); i++) {`: pick each number in turn as the "suspect".
- `int cnt = 0;`: start counting the suspect's appearances from zero.
- `for (int j = 0; j < nums.size(); j++)`: look at every number in the list.
- `if (nums[j] == nums[i]) cnt++;`: each time we see the suspect, add 1.
- `if (cnt == 1) return nums[i];`: seen only once, so it is the lonely number.
- `}`: end of the outer loop.
- `return -1;`: never reached for valid input; it just keeps the compiler happy.

**Why it's slow:** for each of `n` numbers we scan all `n` numbers again, so about `n × n` steps. With `n = 30,000` that is 900 million comparisons. A hash map would make it O(n) time, but it needs O(n) extra memory, which the problem asks us to avoid.

Analogy: to find the one student without a partner in a dance class, you ask every student to walk around the whole hall checking who else has the same name tag. It works, but everyone walks the whole hall.

## 4. Optimized logic
Use **XOR** (written `^` in C++). XOR has two magic rules:
- `a ^ a = 0` (a number cancels itself out).
- `a ^ 0 = a` (zero changes nothing).
- And the order does not matter: `a ^ b ^ a = b`.

So if we XOR **all** the numbers together, every pair cancels to 0, and only the lonely number is left.

Steps:
- Start with `ans = 0`.
- For each number `x`, do `ans = ans ^ x`.
- Return `ans`.

Why this helps:
- **Runtime:** one pass, one tiny CPU operation per number, O(n). XOR is one of the fastest things a processor can do.
- **Memory:** one integer, O(1). No hash map, no sorting, so it scores at the top of LeetCode's memory chart.

Analogy: a room has light switches, all off. Every number flips its own switch. A number that comes twice flips its switch on and then off again. At the end only the lonely number's switch is still on.

## 5. Key concepts
- **XOR (`^`):** a bit operation. For each bit position it gives 1 if the two bits are different and 0 if they are the same. Why it helps here: equal numbers have identical bits, so they give all zeros. Everyday analogy: "odd one out" in a pair game: matching pairs leave the table, the unmatched card stays.
- **XOR cancels pairs in any order (it is commutative and associative):** `4 ^ 1 ^ 2 ^ 1 ^ 2` can be regrouped as `4 ^ (1 ^ 1) ^ (2 ^ 2) = 4 ^ 0 ^ 0 = 4`. Why it helps: we don't need the pairs to sit next to each other or be sorted. Analogy: if you add ₹50 and later take away ₹50, your wallet is back where it started, whatever happened in between.
- **Zero as the starting value:** `0 ^ x = x`, so starting at 0 changes nothing. It is like starting a sum at 0. Analogy: an empty shopping bag before you start putting things in.
- **Range-based for loop (`for (int x : nums)`):** reads "for each `x` in `nums`". Shorter than using an index, and copying an `int` is cheap. Analogy: "for every apple in the basket", instead of "apple number 0, apple number 1, …".
- **Compound assignment (`^=`):** `ans ^= x` is short for `ans = ans ^ x`, the same way `+=` works for adding.

## 6. Code
```cpp
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ans = 0;                  // XOR of nothing is 0
        for (int x : nums) ans ^= x;  // pairs cancel out (a ^ a = 0), the lonely number stays
        return ans;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects. LeetCode creates it and calls our function.
- `public:`: makes the function below callable from outside the class.
- `int singleNumber(vector<int>& nums) {`: our function returns an `int` (the lonely number). The `&` means we get LeetCode's real list, not a copy, so no time or memory is wasted copying it.
- `int ans = 0;                  // XOR of nothing is 0`: our running XOR. Starting at 0 is safe because `0 ^ x = x`.
- `for (int x : nums) ans ^= x;  // pairs cancel out (a ^ a = 0), the lonely number stays`: for every number `x` in the list, flip `ans` by `x`. Pairs wipe each other out.
- `return ans;`: what is left is the number that had no partner.
- `}`: end of the function.
- `};`: end of the class. A C++ class always ends with `};`.

## 8. Dry run (`nums = [4, 1, 2, 1, 2]`)
Numbers in binary (3 bits): 4 = `100`, 1 = `001`, 2 = `010`.

| Step | x | ans before | ans ^ x (binary) | ans after |
|---|---|---|---|---|
| start | | | | 0 (`000`) |
| 1 | 4 | 0 | `000 ^ 100 = 100` | 4 |
| 2 | 1 | 4 | `100 ^ 001 = 101` | 5 |
| 3 | 2 | 5 | `101 ^ 010 = 111` | 7 |
| 4 | 1 | 7 | `111 ^ 001 = 110` | 6 |
| 5 | 2 | 6 | `110 ^ 010 = 100` | 4 |

Answer: `4`. The 1s and the 2s cancelled out.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (count each) | O(n²) | O(1) | each number scans the whole list |
| Hash map count | O(n) | O(n) | fast, but stores up to n/2 + 1 numbers |
| Optimized (XOR) | O(n) | O(1) | one pass, one integer |

No trade-off: XOR wins on both time and memory.

## 10. Tricky parts
- **Negative numbers work too.** XOR works on the bits, and `a ^ a = 0` holds for negatives as well.
- **This only works because the others appear exactly twice** (an even number of times). If they appeared three times (problem 137), plain XOR fails.
- **Order doesn't matter**, so don't sort first: sorting costs O(n log n) for nothing.

## 11. Common mistakes
- Starting `ans` at `nums[0]` and then also XOR-ing `nums[0]` in the loop: that cancels it out.
- Confusing `^` with "power". In C++, `^` is XOR; `2 ^ 3` is `1`, not `8`.
- Reaching for a hash map or sort and missing the O(1) memory requirement.
- Writing `ans = x` instead of `ans ^= x` (keeps only the last number).

## 12. Pattern
**Bit manipulation: XOR to cancel pairs.**

Other problems that use it:
- 268. Missing Number (XOR all indexes with all values)
- 389. Find the Difference (XOR the letters of both strings)
- 137. Single Number II (bit counting, the harder version)
- 260. Single Number III (two lonely numbers: XOR, then split by a set bit)
- 1720. Decode XORed Array

## 13. Memory trick
**"Twins vanish, the loner stays."**

Picture a magic stage. Every time two identical twins step on together, there is a puff of smoke and both disappear. You send all the people across the stage. At the end, only the one person without a twin is still standing.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Every number appears twice except one, which appears once. I must find it in linear time and constant extra space. Is it guaranteed that exactly one number is single?" (Yes.)
2. **Brute force:** "For each number I can count its appearances: O(n²) time, O(1) space."
3. **Better but not enough:** "A hash map of counts gives O(n) time, but O(n) memory, which breaks the constant-space rule. Sorting gives O(n log n)."
4. **The improvement:** "XOR has `a ^ a = 0` and `a ^ 0 = a`, and order doesn't matter. So XOR of everything leaves only the single number. O(n) time, O(1) space."
5. **Edge cases:** "One-element list: the answer is that element. Negative numbers: XOR still works on their bits."
6. **What interviewers look for:** that you know the XOR properties and can say *why* pairs cancel (same bits give 0), and that you move from brute force to hash map to XOR and explain the trade-off at each step. A strong follow-up: "If every other number appeared three times, I'd count the 1-bits at each of the 32 positions and take each count modulo 3."
