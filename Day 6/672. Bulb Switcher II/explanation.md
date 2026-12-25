# 672. Bulb Switcher II (Medium) · Daily Question, 2026-12-25

## 1. Problem in simple words
There are `n` bulbs in a row, numbered 1 to `n`, and all start **on**. There are 4 buttons:
- **Button 1:** flips every bulb.
- **Button 2:** flips the bulbs with even numbers (2, 4, 6, ...).
- **Button 3:** flips the bulbs with odd numbers (1, 3, 5, ...).
- **Button 4:** flips bulbs 1, 4, 7, 10, ... (numbers of the form 3k + 1).

You must press buttons exactly `presses` times in total (any button each time, repeats allowed). How many **different** on/off patterns can the row end up in?

This is the follow-up to Day 5's 319. Bulb Switcher, and like that one, the answer is a bit of maths, not a big simulation.

## 2. Example
- `n = 1`, `presses = 1` → `2`: the bulb ends `[off]` (buttons 1, 3, 4) or `[on]` (button 2 doesn't touch it).
- `n = 2`, `presses = 1` → `3`: `[off, off]`, `[on, off]`, `[off, on]`.
- `n = 3`, `presses = 1` → `4`: `[off, off, off]`, `[off, on, off]`, `[on, off, on]`, `[off, on, on]`.

## 3. Brute force
Keep a set of all patterns that are possible so far. Start with just "all on". For each press, try all 4 buttons on every pattern in the set and collect the results. After `presses` rounds, the size of the set is the answer.

One detail makes this possible at all: the buttons repeat every 6 bulbs (button 2 and 3 repeat every 2, button 4 every 3, and the smallest number both 2 and 3 divide is 6). So bulb 7 always behaves like bulb 1, bulb 8 like bulb 2, and so on. That means the first `min(n, 6)` bulbs decide the whole row, and we can store a pattern as a small number where bit `i` is bulb `i + 1`.

Steps:
- `m = min(n, 6)`. The start pattern is all `m` bits set to 1 (all on).
- Repeat `presses` times: for each pattern and each button, flip the right bulbs and put the result in a new set.
- Return the size of the final set.

```cpp
int m = min(n, 6);
set<int> cur = {(1 << m) - 1};
for (int p = 0; p < presses; p++) {
    set<int> next;
    for (int s : cur)
        for (int b = 0; b < 4; b++) {
            int t = s;
            for (int i = 0; i < m; i++) {
                int label = i + 1;
                if (b == 0 || (b == 1 && label % 2 == 0) || (b == 2 && label % 2 == 1) || (b == 3 && label % 3 == 1))
                    t ^= 1 << i;
            }
            next.insert(t);
        }
    cur = next;
}
return cur.size();
```
- `int m = min(n, 6);`: we only need to track the first 6 bulbs (or fewer if `n` is smaller).
- `set<int> cur = {(1 << m) - 1};`: the set of possible patterns, starting with "all on". `(1 << m) - 1` is a number with the lowest `m` bits set to 1, e.g. `111111` for 6 bulbs.
- `for (int p = 0; p < presses; p++) {`: one round per press.
- `set<int> next;`: the patterns possible after this press.
- `for (int s : cur)`: take each pattern we could be in now.
- `for (int b = 0; b < 4; b++) {`: try each of the 4 buttons (0 to 3 here for buttons 1 to 4).
- `int t = s;`: a copy of the pattern to flip.
- `for (int i = 0; i < m; i++) {`: look at each tracked bulb.
- `int label = i + 1;`: bulb numbers start at 1, bit positions at 0.
- `if (b == 0 || (b == 1 && label % 2 == 0) || (b == 2 && label % 2 == 1) || (b == 3 && label % 3 == 1))`: does this button touch this bulb? All bulbs, even bulbs, odd bulbs, or bulbs 1, 4, 7, ...
- `t ^= 1 << i;`: flip bit `i` (`^` is XOR: 1 becomes 0, 0 becomes 1).
- `}`: end of the bulb loop.
- `next.insert(t);`: save the resulting pattern (the set ignores repeats).
- `}`: end of the button loop.
- `cur = next;`: move to the next round.
- `}`: end of the press loop.
- `return cur.size();`: the number of different patterns.

**Why it's slow:** `presses` can be 1,000, and each round does up to 64 patterns × 4 buttons × 6 bulbs plus set work. It's fast enough to pass, but it's tens of thousands of set operations for an answer that is always between 1 and 8. It's like counting every grain of rice to find out the bag holds "about 1 kg".

Analogy: to know what outfits you can make, you physically try on every combination of clothes, day after day, writing down each look, even after you've clearly run out of new looks.

## 4. Optimized logic
Three observations shrink the whole problem to a few `if`s.

1. **Order doesn't matter, and pressing a button twice cancels out.** Flipping is like a light switch: flip twice and you're back where you started. So all that matters is which buttons were pressed an **odd** number of times. That's at most 2⁴ = 16 combinations.
2. **Button 1 = Button 2 + Button 3.** Flipping evens and then odds flips everything. So the 16 combinations give at most **8** different patterns.
3. **The first 3 bulbs decide everything.** Bulbs 1, 2, 3 already tell which buttons acted (bulb 2 sees buttons 1 and 2; bulb 3 sees buttons 1 and 3; bulb 1 also sees button 4). So `n = 3` already reaches the full 8, and bigger `n` adds nothing new.

Now count, for each case, how many of the 8 patterns you can reach with exactly `presses` presses. A set of `s` different buttons pressed once each can be reached with `presses` presses if `s <= presses` and `presses - s` is even (the extra presses go in cancelling pairs).
- **`presses = 0`:** only "all on" → `1`.
- **`n = 1`:** the one bulb is either on or off → `2` (for any `presses >= 1`).
- **`n = 2`:** with 1 press: `3` patterns. Button 1 gives "off, off", button 2 gives "on, off", and buttons 3 and 4 both give "off, on" (on 2 bulbs they both flip only bulb 1). With 2 or more presses, all `4` patterns of 2 bulbs are possible.
- **`n >= 3`, `presses = 1`:** each of the 4 buttons gives its own pattern → `4`.
- **`n >= 3`, `presses = 2`:** you can use pairs of different buttons, or press one button twice (back to "all on"). That gives `7`. The only pattern you **can't** reach is "button 4 alone", because it needs an odd number of presses.
- **`n >= 3`, `presses >= 3`:** every one of the `8` patterns is reachable.

Why this helps:
- **Runtime:** a few comparisons, O(1). No loops at all, so it's at the top of LeetCode's runtime chart.
- **Memory:** no set, no array, O(1). Top of the memory chart too.

Analogy: a 3-switch puzzle box where you notice the first three lights already tell you which switches were flipped. Once you know that, you don't need to try anything: you just count the possible light patterns on paper.

## 5. Key concepts
- **Flips cancel in pairs (XOR thinking):** flipping twice is the same as not flipping. So only "odd or even number of times" matters per button. Analogy: turning a coin over twice leaves it the same side up.
- **Order doesn't matter:** each button flips a fixed set of bulbs, and flips can be done in any order with the same result. Analogy: adding the same items to your cart in a different order gives the same cart.
- **Dependent buttons:** button 1 equals buttons 2 and 3 together, so it adds no new pattern. Analogy: a "combo meal" button that's just "burger + fries" doesn't give you any new food.
- **Repeating pattern (period 6):** because the buttons follow "every 2nd" and "every 3rd", the row repeats every 6 bulbs; and in fact bulbs 1 to 3 decide the rest. Analogy: tiles on a floor that repeat every few tiles: once you've seen one block, you've seen the whole floor.
- **Parity of presses:** you can reach a set of `s` buttons with `presses` presses only if `presses - s` is even and not negative, since the leftover presses must cancel in pairs.
- **The ternary operator `x ? y : z`:** means "if `x`, then `y`, else `z`". It keeps the small case checks on one line each.

## 6. Code
```cpp
class Solution {
public:
    int flipLights(int n, int presses) {
        if (presses == 0) return 1;                  // nothing pressed: only all-on
        if (n == 1) return 2;                        // one bulb: on or off
        if (n == 2) return presses == 1 ? 3 : 4;
        if (presses == 1) return 4;                  // n >= 3: each button gives its own pattern
        return presses == 2 ? 7 : 8;                 // 2 presses miss one pattern; 3+ reach all 8
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode call the function.
- `int flipLights(int n, int presses) {`: returns how many patterns are possible, given `n` bulbs and the number of presses.
- `if (presses == 0) return 1;                  // nothing pressed: only all-on`: with no presses, the row stays all on: one pattern.
- `if (n == 1) return 2;                        // one bulb: on or off`: a single bulb can only be on or off, and with at least one press both are reachable (button 2 doesn't touch bulb 1, so it can stay on; the others turn it off).
- `if (n == 2) return presses == 1 ? 3 : 4;`: two bulbs have 4 possible patterns. One press gives 3 of them ("on, on" needs no flip, which one press can't give). Two or more presses give all 4.
- `if (presses == 1) return 4;                  // n >= 3: each button gives its own pattern`: from here on `n >= 3`. One press means exactly one button, and the 4 buttons give 4 different rows.
- `return presses == 2 ? 7 : 8;                 // 2 presses miss one pattern; 3+ reach all 8`: two presses reach 7 of the 8 patterns (all but "button 4 alone"); three or more reach all 8.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`n = 3`, `presses = 2`)
Bulbs 1, 2, 3, written as 1 for on and 0 for off. Start `111`. With 2 presses, the possible "odd buttons" are: none (same button twice) or any pair of different buttons.

| Buttons with odd presses | Bulbs flipped | Result |
|---|---|---|
| none (e.g. B1 twice) | none | 111 |
| B1 + B2 | 1, 3 (odd bulbs) | 010 |
| B1 + B3 | 2 (even bulbs) | 101 |
| B1 + B4 | 2, 3 | 100 |
| B2 + B3 | 1, 2, 3 | 000 |
| B2 + B4 | 1, 2 | 001 |
| B3 + B4 | 3 | 110 |

Seven different results: `111, 010, 101, 100, 000, 001, 110`. Missing is `011` (button 4 alone, which needs an odd number of presses). The code reaches `return presses == 2 ? 7 : 8;` and returns `7`. ✓

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (set of patterns, round by round) | O(presses × 64 × 4 × 6) | O(64) | up to 64 patterns of 6 bulbs, each round tries 4 buttons |
| Optimized (case analysis) | O(1) | O(1) | a few comparisons |

No trade-off: the formula is faster and uses no memory. The brute force is still useful as a check: it gives exactly the same answers for every `n` and `presses`, which is how this solution was tested.

## 10. Tricky parts
- **"Exactly `presses` presses":** you can't press 0 times when `presses = 2`, but pressing the same button twice has the same effect. That's why "all on" is reachable with 2 presses but not with 1.
- **Small `n` behave differently:** with 1 or 2 bulbs, some buttons look the same, so fewer patterns exist. Handle `n = 1` and `n = 2` before the general case.
- **`n` above 3 adds nothing:** it's tempting to think more bulbs mean more patterns, but bulbs 1 to 3 already decide all the others.

## 11. Common mistakes
- Simulating all 4^presses press orders, which explodes (4^1000).
- Forgetting the `presses = 0` case and returning 2 or more.
- Returning 8 for `presses = 2` and `n >= 3`, missing that "button 4 alone" needs an odd number of presses.
- Treating `n = 2` like `n >= 3`.

## 12. Pattern
**Find the small state space, then count (math / bit manipulation).** Like Day 5's 319. Bulb Switcher, the trick is to stop simulating and notice what really matters: here, "which buttons were pressed an odd number of times" and "only bulbs 1 to 3 matter".

Other problems that use it:
- 319. Bulb Switcher
- 1375. Number of Times Binary String Is Prefix-Aligned
- 136. Single Number (XOR: pairs cancel out)
- 1529. Minimum Suffix Flips
- 995. Minimum Number of K Consecutive Bit Flips

## 13. Memory trick
**"Twice is nothing, three bulbs tell all: 1, 2, 3 / 4, 7, 8."**

Picture a light switch panel with 4 switches where flipping a switch twice is like never touching it. You only look at the first three bulbs, like reading the first three digits of a phone number to know the area. Then remember the answers for `n >= 3` as a little countdown: 1 press → 4 looks, 2 presses → 7 looks, 3 or more → all 8.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "All `n` bulbs start on, 4 buttons with fixed flip patterns, exactly `presses` presses. Count distinct final states. Can `presses` be 0? Up to 1000?" (Yes and yes.)
2. **Brute force:** "Simulating every press order is 4^presses, impossible. A smarter brute force keeps a set of reachable states round by round, using that the pattern repeats every 6 bulbs."
3. **Spot the waste:** "Flips cancel in pairs and order doesn't matter, so only the parity of each button matters: 16 combos. Button 1 is buttons 2 and 3 together, so at most 8 states. And bulbs 1 to 3 already pin down which buttons acted."
4. **The improvement:** "So I count reachable states by cases: 0 presses gives 1; n = 1 gives 2; n = 2 gives 3 or 4; n ≥ 3 gives 4, 7 or 8 for 1, 2 or 3+ presses. O(1) time and space."
5. **Edge cases:** "`presses = 0`. `n = 1` and `n = 2`, where buttons overlap. `presses = 2`, where the single button-4 state is unreachable because of parity."
6. **What interviewers look for:** that you don't stop at a simulation; that you can **explain** each reduction (cancelling pairs, a dependent button, a short repeating pattern); and that you check the formula against a brute force for small inputs. A strong move: "Let me verify `n = 3, presses = 2` by listing the 7 states", and doing it on the board.
