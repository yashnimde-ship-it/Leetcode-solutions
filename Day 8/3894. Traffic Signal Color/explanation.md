# 3894. Traffic Signal Color (Easy) · Daily Question, 2026-12-27

## 1. Problem in simple words
You get one number, `timer`: the seconds left on a traffic signal. Return the signal's colour as a word, using these rules:
- `timer == 0` → `"Green"`
- `timer == 30` → `"Orange"`
- `30 < timer <= 90` → `"Red"`
- anything else → `"Invalid"`

`timer` is between 0 and 1000.

## 2. Example
- `timer = 60` → `"Red"` (60 is above 30 and at most 90)
- `timer = 5` → `"Invalid"` (no rule fits 5)
- `timer = 30` → `"Orange"`
- `timer = 90` → `"Red"`, `timer = 91` → `"Invalid"`

## 3. Brute force
A "brute force" here would be to build a lookup table for every possible value from 0 to 1000, fill in each colour, and read the answer from the table.

Steps:
- Make an array of 1001 strings, all `"Invalid"`.
- Set slot 0 to `"Green"`, slot 30 to `"Orange"`, slots 31 to 90 to `"Red"`.
- Return `table[timer]`.

```cpp
vector<string> table(1001, "Invalid");
table[0] = "Green";
table[30] = "Orange";
for (int t = 31; t <= 90; t++) table[t] = "Red";
return table[timer];
```
- `vector<string> table(1001, "Invalid");`: 1001 slots (for 0 to 1000), each holding the word "Invalid".
- `table[0] = "Green";`: the green rule.
- `table[30] = "Orange";`: the orange rule.
- `for (int t = 31; t <= 90; t++) table[t] = "Red";`: every value from 31 to 90 is red.
- `return table[timer];`: read the answer.

**Why it's wasteful:** it builds 1001 strings on the heap to answer one question. That costs time and memory, all for a check that a few `if`s can do directly.

Analogy: to tell a friend what colour the signal is, you first paint a poster with every possible second from 0 to 1000 and its colour, then look up one number on it.

## 4. Optimized logic
Just check the rules in order and return as soon as one matches.

Steps:
- If `timer == 0`, return `"Green"`.
- If `timer == 30`, return `"Orange"`.
- If `timer > 30 && timer <= 90`, return `"Red"`.
- Otherwise return `"Invalid"`.

Why this helps:
- **Runtime:** at most three comparisons, O(1). **Early returns** mean that as soon as a rule fits, we stop.
- **Memory:** no table and no extra variables, O(1). The only string is the one we return.
- The order of checks doesn't change the answer here, because the rules never overlap (0, 30 and 31..90 are separate), but checking the single values first keeps it easy to read.

Analogy: a traffic constable looks at the timer and says the colour at once: zero means go, thirty means get ready, thirty-one to ninety means stop, anything else means the signal is broken.

## 5. Key concepts
- **Early return:** `return` ends the function right away. Why it helps: no `else` chains and no wasted checks. Analogy: once a shop's guard finds your name on the list, he lets you in and stops reading.
- **Ranges with `&&`:** `timer > 30 && timer <= 90` means both must be true: strictly above 30 and at most 90. Why it matters: getting `>` vs `>=` right is the whole problem. Analogy: a ride that allows children taller than 120 cm and at most 150 cm.
- **The catch-all case:** the last `return "Invalid";` covers every value no rule handled (1 to 29 and 91 to 1000). Why it matters: every path of the function must return something.
- **Returning a string literal:** `return "Green";` turns the text into a `std::string` for the answer. The function's return type `string` makes that happen automatically.
- **Non-overlapping rules:** because the rules can't both be true, the order of the `if`s is free. When rules do overlap, order matters.

## 6. Code
```cpp
class Solution {
public:
    string trafficSignal(int timer) {
        if (timer == 0) return "Green";
        if (timer == 30) return "Orange";
        if (timer > 30 && timer <= 90) return "Red";
        return "Invalid";  // every other value, like 5 or 100
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable from outside.
- `string trafficSignal(int timer) {`: takes the seconds left and returns the colour as a `string`. `timer` is a plain `int`, so no `&` is needed: copying one number is free.
- `if (timer == 0) return "Green";`: exactly 0 seconds means green. `==` compares; a single `=` would assign and be a bug.
- `if (timer == 30) return "Orange";`: exactly 30 seconds means orange.
- `if (timer > 30 && timer <= 90) return "Red";`: from 31 up to and including 90 means red.
- `return "Invalid";  // every other value, like 5 or 100`: nothing matched, so the reading is invalid.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run
| timer | timer == 0? | timer == 30? | 30 < timer <= 90? | Returns |
|---|---|---|---|---|
| 60 | no | no | yes | "Red" |
| 5 | no | no | no | "Invalid" |
| 0 | yes | - | - | "Green" |
| 30 | no | yes | - | "Orange" |
| 90 | no | no | yes (90 <= 90) | "Red" |
| 91 | no | no | no | "Invalid" |

A dash means that check never runs, because an earlier `return` already ended the function.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (lookup table) | O(1001) to build | O(1001) strings | fills a table for every possible value |
| Direct checks (ours) | O(1) | O(1) | at most three comparisons |

No trade-off: the direct checks are both faster and smaller.

## 10. Tricky parts
- **30 is Orange, not Red.** The red range starts *above* 30 (`>`), so 30 must not fall into it.
- **90 is Red.** The red range includes 90 (`<=`).
- **Values from 1 to 29** are Invalid, even though they sit between Green and Orange.
- **Capital letters:** return exactly `"Green"`, `"Orange"`, `"Red"`, `"Invalid"`. `"red"` would be judged wrong.

## 11. Common mistakes
- Writing `timer >= 30` for red, which makes 30 return "Red" if the orange check comes later.
- Writing `timer < 90`, which makes 90 return "Invalid".
- Using `=` instead of `==` in a check (`if (timer = 0)` assigns 0 and is always false).
- Forgetting the final `return "Invalid";`, so the function can end without returning.

## 12. Pattern
**Direct simulation of rules (if-chain with early returns).** No data structure needed; the skill is reading the conditions exactly, especially range boundaries. It's the same care with boundaries you used in Day 3's 704. Binary Search (`<=` vs `<`).

Other problems that use it:
- 2236. Root Equals Sum of Children
- 1812. Determine Color of a Chessboard Square
- 2469. Convert the Temperature

## 13. Memory trick
**"Zero go, thirty slow, thirty-one to ninety no, else broken."**

Picture a Mumbai signal with a countdown. At 0 it turns green and the bikes zoom. At exactly 30 it blinks orange. From 31 up to 90 it glows red and everyone waits. Any other number on the display means the signal is broken, so a constable writes "Invalid" on his notepad.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Map the timer to a colour: 0 is green, 30 is orange, 31 to 90 is red, everything else invalid. Is the red range strictly above 30 and including 90?" Asking about the boundaries shows care.
2. **Brute force first:** "I could precompute a table for all 1001 values, but that's wasteful for one query."
3. **Spot the waste:** "The rules are just three conditions; I can check them directly."
4. **The improvement:** "Three if-checks with early returns: O(1) time, O(1) space."
5. **Edge cases:** say them out loud: 0, 30, 31, 90, 91, and a value between 1 and 29.
6. **What interviewers look for:** on an easy question like this, they look for clean code, exact boundaries and testing the edges before saying "done". Running through 30 and 90 in your head is what separates a correct answer from an off-by-one.
