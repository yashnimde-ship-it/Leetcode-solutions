# 238. Product of Array Except Self (Medium)

## 1. Problem in simple words
You get a list `nums`. Build a new list `answer` where `answer[i]` is **all the numbers multiplied together, except `nums[i]` itself**. Two rules: it must be O(n) time, and you **can't use division**. (Every product you'll make fits in a normal `int`.)

## 2. Example
- `nums = [1, 2, 3, 4]` → `[24, 12, 8, 6]`.
  - `answer[0] = 2 × 3 × 4 = 24`
  - `answer[1] = 1 × 3 × 4 = 12`
  - `answer[2] = 1 × 2 × 4 = 8`
  - `answer[3] = 1 × 2 × 3 = 6`
- `nums = [-1, 1, 0, -3, 3]` → `[0, 0, 9, 0, 0]`. Every product that includes the 0 is 0; only the spot of the 0 itself gets `-1 × 1 × -3 × 3 = 9`.

Why not "multiply everything, then divide by `nums[i]`"? Division isn't allowed, and it breaks on zeros anyway (you can't divide by 0).

## 3. Brute force
For each position, multiply all the other numbers.

Steps:
- For each `i`, start a product at 1.
- For each `j`, if `j != i`, multiply in `nums[j]`.
- Store it in `answer[i]`.

```cpp
int n = nums.size();
vector<int> ans(n, 1);
for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
        if (j != i) ans[i] *= nums[j];
return ans;
```
- `int n = nums.size();`: how many numbers there are.
- `vector<int> ans(n, 1);`: an answer list of `n` ones (1 is the "starting value" for multiplying, like 0 is for adding).
- `for (int i = 0; i < n; i++)`: pick the position we're filling.
- `for (int j = 0; j < n; j++)`: go over every number.
- `if (j != i) ans[i] *= nums[j];`: multiply in every number except the one at `i`. `a *= b` means `a = a * b`.
- `return ans;`: done.

**Why it's slow:** `n × n` multiplications. With 1,00,000 numbers, that's 10 billion steps: Time Limit Exceeded. And we keep redoing the same multiplications: `answer[1]` and `answer[2]` both multiply 4 and many others again.

Analogy: 100 friends split a bill, and for each person you re-add everyone else's share from scratch, 100 separate times.

## 4. Optimized logic
**Split "everything except me" into two parts: the product of everything on my left, times the product of everything on my right.**

`answer[i] = (nums[0] × ... × nums[i-1]) × (nums[i+1] × ... × nums[n-1])`

Steps:
- **Pass 1, left to right:** fill `ans[i]` with the product of everything to the left of `i`. `ans[0] = 1` (nothing on the left). Then `ans[i] = ans[i-1] × nums[i-1]`: the left product for `i` is the left product for `i-1`, times one more number.
- **Pass 2, right to left:** keep one variable `right` = product of everything to the right of `i`, starting at 1. At each `i`, multiply `ans[i]` by `right`, then fold `nums[i]` into `right` for the next position on the left.
- Return `ans`.

Why this helps:
- **Runtime:** two simple passes, O(n). Each product is built from the previous one with one multiplication, so nothing is repeated.
- **Memory:** O(1) extra besides the answer. The textbook version keeps two arrays (`left[]` and `right[]`), using 2n extra ints. We store left products directly in `ans` and keep the right product in one variable, so the only array is the one we have to return anyway. That's what scores well on LeetCode's memory chart.
- **No division:** so zeros cause no trouble at all.

Analogy: a queue of students passing a ball and a running total. Walking from the front, each student is told "the product of everyone ahead of you". Then walking back from the end, each one is told "the product of everyone behind you". Multiply the two numbers each student heard, and they have the product of everyone except themselves.

## 5. Key concepts
- **Prefix product:** the product of all elements before index `i`. Built in one pass because `prefix[i] = prefix[i-1] × nums[i-1]`. Analogy: a running total on a shop's bill, but multiplying instead of adding.
- **Suffix product:** the same idea from the right end.
- **Re-using the output array:** we store the prefix products directly in `ans`, then multiply in the suffix. The output doesn't count as extra space, so extra space stays O(1).
- **Identity value 1:** starting at 1 is like starting a sum at 0: multiplying by 1 changes nothing, so "no elements" gives product 1.
- **Why division is avoided:** besides the rule, `total / nums[i]` fails when `nums[i] == 0`.
- **`vector<int> ans(n)`:** creates exactly `n` ints (all 0) in one allocation; no over-reserving, no resizing.

## 6. Code
```cpp
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n);
        ans[0] = 1;
        for (int i = 1; i < n; i++) ans[i] = ans[i - 1] * nums[i - 1];  // product of everything left of i
        int right = 1;                                                // product of everything right of i
        for (int i = n - 1; i >= 0; i--) {
            ans[i] *= right;
            right *= nums[i];
        }
        return ans;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call our function.
- `vector<int> productExceptSelf(vector<int>& nums) {`: takes the numbers by reference (`&`, no copy) and returns a new vector of answers.
- `int n = nums.size();`: store the length once. `nums.size()` is an unsigned number; assigning it to `int` converts it, which is safe here (n ≤ 10⁵).
- `vector<int> ans(n);`: the answer vector with exactly `n` slots. This is the only array we create, and we must return it anyway.
- `ans[0] = 1;`: nothing is to the left of index 0, so its left product is 1.
- `for (int i = 1; i < n; i++) ans[i] = ans[i - 1] * nums[i - 1];`: for each later index, the left product is the previous left product times the number just before `i`. After this loop, `ans[i]` holds the product of `nums[0..i-1]`.
- `int right = 1;`: the product of everything to the right of the current index. At the far right, that's nothing, so 1.
- `for (int i = n - 1; i >= 0; i--) {`: walk from the last index back to the first.
- `ans[i] *= right;`: multiply the left product already in `ans[i]` by the right product. Now `ans[i]` is "everything except `nums[i]`".
- `right *= nums[i];`: include `nums[i]` in the right product, because for the next index to the left, `nums[i]` is on its right side.
- `}`: end of the second loop.
- `return ans;`: return the answers. Modern C++ moves (or directly builds) the returned vector, so no copy is made.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`nums = [1, 2, 3, 4]`)
Pass 1 (left products):
| i | ans[i] = ans[i-1] × nums[i-1] | ans |
|---|---|---|
| 0 | 1 (start) | [1, _, _, _] |
| 1 | 1 × 1 = 1 | [1, 1, _, _] |
| 2 | 1 × 2 = 2 | [1, 1, 2, _] |
| 3 | 2 × 3 = 6 | [1, 1, 2, 6] |

Pass 2 (multiply by right products):
| i | right before | ans[i] × right | right after (× nums[i]) | ans |
|---|---|---|---|---|
| 3 | 1 | 6 × 1 = 6 | 4 | [1, 1, 2, 6] |
| 2 | 4 | 2 × 4 = 8 | 12 | [1, 1, 8, 6] |
| 1 | 12 | 1 × 12 = 12 | 24 | [1, 12, 8, 6] |
| 0 | 24 | 1 × 24 = 24 | 24 | [24, 12, 8, 6] |

Answer: `[24, 12, 8, 6]`.

## 9. Complexity
| Version | Time | Extra space (not counting the answer) | Why |
|---|---|---|---|
| Brute force | O(n²) | O(1) | redo the product for each index |
| Prefix + suffix arrays | O(n) | O(n) | two helper arrays of size n |
| Optimized | O(n) | O(1) | prefix stored in `ans`, suffix in one variable |

The helper-array version and ours have the same speed; ours saves two arrays of up to 1,00,000 ints (about 800 KB), so it's strictly better.

## 10. Tricky parts
- **Zeros:** handled automatically, since we never divide.
- **Order of the two lines in pass 2:** first `ans[i] *= right`, then `right *= nums[i]`. Swapping them would include `nums[i]` in its own answer.
- **Starting values are 1, not 0:** starting a product at 0 makes everything 0.

## 11. Common mistakes
- Using division (not allowed, and fails on zeros).
- Making separate `left` and `right` arrays (works, but wastes memory).
- Off-by-one errors: using `nums[i]` instead of `nums[i-1]` in pass 1.
- Looping the second pass with `size_t i` and `i >= 0`: unsigned numbers are never below 0, so the loop never ends. Use `int`.

## 12. Pattern
**Prefix and suffix (running products or sums from both ends).** Also used in:
- 724. Find Pivot Index
- 42. Trapping Rain Water (left max and right max)
- 1480. Running Sum of 1d Array
- 303. Range Sum Query - Immutable
- 2256. Minimum Average Difference

## 13. Memory trick
**"Left times right, skip yourself."**
Picture yourself standing in a line at the railway ticket counter. The person in front shouts back the product of everyone ahead of you, and the person behind shouts forward the product of everyone behind you. You multiply the two numbers you hear, and you're never part of either one.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "For each index, the product of all other elements, O(n), no division. Products fit in 32 bits. There can be zeros and negatives."
2. **Brute force:** "Double loop, skip j == i. O(n²), too slow for 10^5."
3. **Spot the waste:** "Everything except i is just (everything left of i) × (everything right of i), and those can be built incrementally."
4. **The improvement:** "Prefix products in the output array going left to right, then a single running suffix product going right to left. O(n) time, O(1) extra space besides the output."
5. **Edge cases:** "One zero (only that index is non-zero), two zeros (all zeros), negatives, length 2."
6. **What interviewers look for:** that you explain why division is a bad idea even if allowed (zeros), that you reach the prefix/suffix idea yourself, and that you answer the follow-up about O(1) space by reusing the output array. Say clearly that the output array doesn't count as extra space.
