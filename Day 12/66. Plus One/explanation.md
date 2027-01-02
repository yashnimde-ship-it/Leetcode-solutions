# 66. Plus One (Easy)

## 1. Problem in simple words
A big number is stored as a vector of its digits, most important digit first: `[1,2,3]` means 123. Add **one** to the number and return the new digits.

`digits` has 1 to 100 digits, each 0 to 9, and there are no leading zeros (except the number 0 itself). 100 digits is far too big for `int` or even `long long` (which hold about 19 digits), so you **can't** just turn it into a number, add 1 and turn it back. You have to add like you did in school: from the right, with a carry.

## 2. Example
```
[1,2,3]   → [1,2,4]      (123 + 1 = 124)
[4,3,2,1] → [4,3,2,2]
[1,9,9]   → [2,0,0]      (the carry moves left twice)
[9]       → [1,0]
[9,9,9]   → [1,0,0,0]    (the answer is one digit longer)
```

## 3. Brute force
A first idea: do full school addition of the number and "000…01", building the answer in a new vector from the right, then reverse it.

Steps:
- Start with `carry = 1` (that's the "+1").
- Walk from the last digit to the first, computing `d + carry`, pushing `sum % 10` into a new vector and keeping `sum / 10` as the carry.
- If a carry is left at the end, push it.
- Reverse the new vector, because we built it backwards.

```cpp
vector<int> plusOne(vector<int>& digits) {
    vector<int> res;
    int carry = 1;
    for (int i = (int)digits.size() - 1; i >= 0; i--) {
        int sum = digits[i] + carry;
        res.push_back(sum % 10);
        carry = sum / 10;
    }
    if (carry) res.push_back(carry);
    reverse(res.begin(), res.end());
    return res;
}
```
- `vector<int> plusOne(vector<int>& digits) {`: `&` means we read the caller's vector directly, without copying it.
- `vector<int> res;`: a new empty vector for the answer.
- `int carry = 1;`: the 1 we are adding, treated as a carry into the last digit.
- `for (int i = (int)digits.size() - 1; i >= 0; i--) {`: walk from the last index down to 0.
- `int sum = digits[i] + carry;`: this column's total, at most 9 + 1 = 10.
- `res.push_back(sum % 10);`: `%` gives the remainder, the digit that stays in this column.
- `carry = sum / 10;`: integer division gives 1 if the column overflowed, else 0.
- `}`: end of the loop.
- `if (carry) res.push_back(carry);`: a leftover carry becomes a new leading digit.
- `reverse(res.begin(), res.end());`: flip it, since we added digits from the right.
- `return res;`: the answer.
- `}`: end of the function.

**Why it's wasteful:** it always touches every digit and builds a whole new vector plus a reverse, even for `[1,2,3]` where only the last digit changes. Most of the time, adding 1 changes only the last digit.

Analogy: a car's odometer goes from 12,345 to 12,346. The brute force takes every wheel off and puts them all back, instead of turning only the last wheel.

## 4. Optimized logic
Think about when the carry keeps going: **only through 9s**.

- Walk from the last digit to the left.
- If the digit is **less than 9**, add 1 to it and you are **done**: nothing further left can change. Return right away.
- If the digit is **9**, it becomes 0 and the carry moves one place left. Keep going.
- If you fall off the left end, every digit was 9 (like 999). Now all are 0, and the answer is `1` followed by all those zeros: set the first digit to 1 and add one 0 at the end.

Why this is better:
- **Runtime:** early return. For most numbers only the last digit is touched: O(1) typical, O(n) only when the number ends in many 9s.
- **Memory:** we change the caller's vector in place and hand it back with `move()`, so no second vector is made. In the all-9s case, `push_back` grows it by one slot.

Analogy: the odometer again. Turn the last wheel. It only pushes the next wheel if it rolls over from 9 to 0. 0999 → 1000 is the only time every wheel moves.

## 5. Key concepts
- **Carry:** when a column goes past 9, write the last digit and pass 1 to the next column on the left. *Why it helps here:* it's exactly how +1 works on digits. *Analogy:* making change; ten ₹1 coins turn into one ₹10 note.
- **Early return:** leave the function as soon as the answer is known. *Why it helps here:* once a digit under 9 absorbs the carry, nothing to the left changes. *Analogy:* once the hungry guest gets the last samosa, nobody else needs to be asked.
- **Only 9s pass the carry on:** 0–8 plus 1 never overflows. *Why it helps here:* it tells us exactly when to keep walking. *Analogy:* only a full bucket (9) spills into the next one.
- **The all-9s case makes the number one digit longer:** 99…9 + 1 = 100…0. *Why it helps here:* after the loop every digit is already 0, so we only set the front to 1 and add one 0 at the back, without shifting the whole vector. *Analogy:* instead of squeezing a new car onto the front of a train, repaint the first car and add an empty car at the end; the train looks the same.
- **`move()`:** `std::move` says "I'm done with this object, take its memory instead of copying it". *Why it helps here:* `digits` is a reference parameter, so a plain `return digits;` would copy all its digits into the return value. `return move(digits);` hands over its storage instead. *Analogy:* handing someone your suitcase instead of packing an identical second suitcase for them.
- **`(int)` cast on `size()`:** `size()` returns an unsigned type. *Why it helps here:* `i` counts down to -1, which an unsigned number can't hold, so we convert to `int` first. *Analogy:* a lift panel with no negative floors can't go to the basement.

## 6. Code
```cpp
class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        for (int i = (int)digits.size() - 1; i >= 0; i--) {
            if (digits[i] < 9) {                      // no carry needed
                digits[i]++;
                return move(digits);                  // hand the same vector back, no copy
            }
            digits[i] = 0;                            // 9 + 1 = 10: write 0, carry 1 to the left
        }
        digits[0] = 1;                                // every digit was 9: 99..9 + 1 = 100..0
        digits.push_back(0);
        return move(digits);
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wants the code inside a class named `Solution`.
- `public:`: the function below is callable from LeetCode's test code.
- `vector<int> plusOne(vector<int>& digits) {`: returns the new digits. `&` means `digits` is the caller's own vector, not a copy, so we can change it in place.
- `for (int i = (int)digits.size() - 1; i >= 0; i--) {`: start at the last index (`size() - 1`), go left while `i >= 0`. The `(int)` cast makes `size()` signed so the loop can end at -1 safely.
- `if (digits[i] < 9) {                      // no carry needed`: a digit from 0 to 8 can take the +1 without overflowing.
- `digits[i]++;`: add 1 to this digit. `++` increases it by one in place.
- `return move(digits);                  // hand the same vector back, no copy`: we're done. `move()` passes the vector's memory to the return value instead of copying the digits. The caller doesn't use `digits` afterwards, so this is safe.
- `}`: end of the `if`.
- `digits[i] = 0;                            // 9 + 1 = 10: write 0, carry 1 to the left`: this digit was 9, so it becomes 0, and the loop moves one place left to add the carry there.
- `}`: end of the loop.
- `digits[0] = 1;                                // every digit was 9: 99..9 + 1 = 100..0`: we only get here if every digit was 9, so every digit is now 0. Setting the first one to 1 gives `1 0 0 … 0`, one digit short.
- `digits.push_back(0);`: add one more 0 at the end, making it the right length (for 999 → 1000, four digits).
- `return move(digits);`: return the vector without copying it.
- `}`: end of the function.
- `};`: end of the class; the `;` is required.

## 8. Dry run
**Input `[1,9,9]`:**

| i | digits[i] | < 9? | Action | digits after |
|---|---|---|---|---|
| 2 | 9 | no | set to 0, carry left | [1,9,0] |
| 1 | 9 | no | set to 0, carry left | [1,0,0] |
| 0 | 1 | yes | add 1, return | [2,0,0] |

**Input `[9,9]`:** i = 1 → `[9,0]`, i = 0 → `[0,0]`, loop ends. `digits[0] = 1` → `[1,0]`, `push_back(0)` → `[1,0,0]`. 99 + 1 = 100 ✓

## 9. Complexity
- **Brute force:** time O(n) always; space O(n) for the new vector.
- **Optimized:** time O(n) in the worst case (all 9s), but O(1) for most inputs thanks to the early return; space O(1) extra, since we reuse the input. Only the all-9s case grows the vector by one slot, which may reallocate it once.
- **Trade-off:** changing the input vector is fine on LeetCode and saves memory. If a caller needed the original digits kept, you'd copy first and lose that saving.

## 10. Tricky parts
- **The number can be 100 digits long**, so converting to `long long` overflows. Always work digit by digit.
- **All 9s** need one extra digit. Forgetting it turns 999 into 000.
- **The loop counter needs a signed type** because it must reach -1 to stop.

## 11. Common mistakes
- `for (size_t i = digits.size() - 1; i >= 0; i--)`: `size_t` is never negative, so `i >= 0` is always true and the loop runs forever (or crashes).
- Using `digits.insert(digits.begin(), 1)` for the all-9s case: it works, but shifts every digit one place right; setting the front to 1 and pushing a 0 at the back is cheaper.
- Adding 1 to every digit, or only to the last digit without handling 9.
- Returning `digits` without `move()`: correct, but it copies the whole vector.

## 12. Pattern
**Digit-by-digit arithmetic with a carry** (school addition from the right).

Other problems with it: 2. Add Two Numbers (today!, the linked-list version), 67. Add Binary, 415. Add Strings, 43. Multiply Strings, 989. Add to Array-Form of Integer.

## 13. Memory trick
**"Only a 9 passes the carry; anything else swallows it and stops."**

Picture an odometer. You flick the last wheel. If it shows 0–8, it just clicks one up and the job is over. If it shows 9, it spins to 0 and kicks the wheel on its left. Only 9999 makes every wheel spin and pops a new "1" wheel out in front.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "The number is a vector of digits, most significant first, up to 100 digits. I add 1 and return the digits. Can I modify the input?" Point out that 100 digits won't fit in `long long`; interviewers often wait to see if you notice.
2. **Brute force:** "Full school addition into a new vector, then reverse it. O(n) time and O(n) space."
3. **Spot the waste:** "Adding 1 only keeps carrying through 9s. As soon as I hit a digit under 9, I can stop."
4. **The improvement:** "Walk from the right: digit under 9, add 1 and return; a 9 becomes 0 and I continue. If all were 9, the answer is 1 followed by n zeros. O(n) worst case, O(1) typical, O(1) extra space."
5. **Edge cases:** `[9]`, `[9,9,9]`, `[0]`, a 9 in the middle like `[1,9,8]` (no carry reaches it), a single digit.
6. **What interviewers look for:** noticing the overflow problem, the early return, handling all 9s correctly, and using a signed loop counter. A good follow-up to offer: "The same loop with a carry variable adds any two numbers, as in Add Strings or Add Two Numbers."
