# 20. Valid Parentheses (Easy)

## 1. Problem in simple words
You get a string `s` made only of the brackets `(`, `)`, `{`, `}`, `[` and `]`. Return `true` if the brackets are properly matched, which means:
- every opening bracket is closed by the **same type** of bracket,
- brackets close in the **correct order** (the most recently opened one closes first),
- every closing bracket has an opening partner.

## 2. Example
- `s = "()"` → `true`
- `s = "()[]{}"` → `true`
- `s = "(]"` → `false`, because `(` is closed by the wrong type.
- `s = "([])"` → `true`, because the inner `[]` closes before the outer `()`.
- `s = "([)]"` → `false`, because `(` tries to close while `[` is still open.

## 3. Brute force
Idea: keep deleting every directly matched pair `()`, `{}` or `[]` until nothing changes. If the string becomes empty, it was valid.

Steps:
- Look for `"()"`, `"{}"` or `"[]"` anywhere in the string.
- Delete it.
- Repeat until no such pair is left.
- Valid if the string is now empty.

```cpp
while (true) {
    size_t pos;
    if ((pos = s.find("()")) != string::npos) s.erase(pos, 2);
    else if ((pos = s.find("{}")) != string::npos) s.erase(pos, 2);
    else if ((pos = s.find("[]")) != string::npos) s.erase(pos, 2);
    else break;
}
return s.empty();
```
- `while (true) {`: keep going until we explicitly stop.
- `size_t pos;`: will hold the position where a pair is found.
- `s.find("()")`: searches for "()" and gives its position, or `string::npos` if not found.
- `s.erase(pos, 2);`: deletes the 2 characters of that pair.
- The two `else if` lines do the same for `{}` and `[]`.
- `else break;`: no pair found, so stop the loop.
- `return s.empty();`: if everything got deleted, the brackets matched perfectly.

**Why it's slow:** each pass searches the whole string and deletes only one pair, and deleting shifts the rest of the string. For a string of length `n` this can be O(n²).

Analogy: it's like tidying a messy room by scanning the whole room, picking up one sock pair, then scanning the whole room again from the door for the next pair.

## 4. Optimized logic
Use a stack, but instead of storing the opening bracket, store **the closing bracket we expect next**.
- If the string has an odd number of characters, it can never be valid, so return `false` straight away.
- Read the string from left to right.
- Opening bracket: push its partner. For `(` push `)`, for `{` push `}`, for `[` push `]`.
- Closing bracket: it must be exactly the bracket on top of the stack. If the stack is empty or the top is different, return `false`. If it matches, pop it off.
- At the end, the string is valid only if the stack is empty (nothing left waiting).

Storing the expected closer turns the long "which opener matches this closer?" check into one simple comparison: `st.back() != c`.

Analogy: a pile of plates where each plate has the name of the person who must collect it written on it. When someone comes to collect, they can only take the **top** plate, and it must have their name. No looking up a table of who pairs with whom.

## 5. Key concepts
- **Stack (LIFO):** a "last in, first out" container. You can only add to, look at, or remove from the top. It helps because brackets close in reverse order of opening, which is exactly LIFO. Everyday analogy: a stack of chapatis in a dabba. The last one put in is the first one you take out.
- **`string` used as a stack:** `std::string` has `push_back()`, `back()` and `pop_back()`, so it works as a stack of characters. It helps because it stores characters in one continuous block of memory, which is faster than `std::stack<char>` (built on `deque`, which splits memory into chunks). Analogy: a single long shelf instead of several small cupboards.
- **`reserve()`:** `st.reserve(s.size())` books enough room for the worst case up front, so the string never has to grow and copy itself.
- **Push the expected closer:** we store what we are waiting for, not what we saw. It helps because matching becomes a single equality check.
- **Odd-length shortcut:** every valid string is made of pairs, so its length must be even. It helps because we reject half of all bad inputs without reading them.
- **Nesting:** `([])` is like Russian dolls. The innermost doll must close before the outer one. A stack naturally tracks "what's innermost right now".
- **Early exit:** as soon as something is wrong, we return `false` without reading the rest.

## 6. Code
```cpp
class Solution {
public:
    bool isValid(string s) {
        if (s.size() % 2 != 0) return false;    // odd length can never match
        string st;                              // string used as a fast stack
        st.reserve(s.size());
        for (char c : s) {
            if (c == '(') st.push_back(')');    // push the closer we expect
            else if (c == '{') st.push_back('}');
            else if (c == '[') st.push_back(']');
            else {
                if (st.empty() || st.back() != c) return false;
                st.pop_back();
            }
        }
        return st.empty();
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer in a class called `Solution`.
- `public:`: makes the function usable from outside the class, so LeetCode can call it.
- `bool isValid(string s) {`: takes the bracket string and returns true or false.
- `if (s.size() % 2 != 0) return false;`: `%` gives the remainder after dividing by 2. A remainder of 1 means odd length, which can never be fully paired.
- `string st;`: an empty string that we use as our stack of expected closing brackets.
- `st.reserve(s.size());`: books room for the worst case (all openers), so the string never resizes.
- `for (char c : s) {`: goes through each character of the string, calling it `c`.
- `if (c == '(') st.push_back(')');`: an opening round bracket, so we now expect a `)`. Push it on top.
- `else if (c == '{') st.push_back('}');`: same for curly brackets.
- `else if (c == '[') st.push_back(']');`: same for square brackets.
- `else {`: otherwise `c` is a closing bracket.
- `if (st.empty() || st.back() != c) return false;`: if nothing is waiting, or the bracket we expected on top isn't this one, the string is invalid. `||` means "or", and C++ checks `st.empty()` first, so `st.back()` never runs on an empty string.
- `st.pop_back();`: it matched, so remove that expected closer from the top.
- `}`: closes the `else`.
- `}`: closes the `for` loop.
- `return st.empty();`: if any closers are still expected, e.g. `"(("`, it's invalid. Empty stack means everything matched.
- `}`: closes the function.
- `};`: closes the class.

## 8. Dry run (`s = "([)]"`)
Length is 4 (even), so we continue.

| Step | c | Type | Stack before | Action | Stack after |
|------|---|------|--------------|--------|-------------|
| 1 | ( | open | "" | push `)` | ")" |
| 2 | [ | open | ")" | push `]` | ")]" |
| 3 | ) | close | ")]" | top is `]`, not `)` | return `false` |

Answer: `false`. The `[` opened after `(`, so `]` must come first.

Quick second run, `s = "([])"`: push `)`, push `]`, `]` equals top → pop, `)` equals top → pop, stack empty → `true`.

## 9. Time and space complexity
| Approach | Time | Extra space |
|----------|------|-------------|
| Repeated delete (brute force) | O(n²) | O(n) for the string copy |
| Stack of expected closers (our code) | O(n) | O(n) in the worst case, e.g. `"(((((("` |

The big-O is the same as a normal `stack<char>` solution. The string-as-stack, `reserve()` and odd-length check make it faster in practice.

## 10. Tricky parts
- **Check `empty()` before `back()`.** Calling `back()` on an empty string is undefined behaviour and can crash. Putting `st.empty()` first in the `||` makes C++ skip `back()` when the stack is empty (this is called short-circuit evaluation).
- **Leftover closers.** A string like `"(("` never triggers a `return false` inside the loop, so the final `st.empty()` check is essential.
- **We compare with the closer, not the opener.** Because we pushed `)` for `(`, a closing `)` must equal the top exactly.

## 11. Common mistakes
- Swapping the order to `st.back() != c || st.empty()`, which calls `back()` on an empty stack and crashes on input like `"]"`.
- Returning `true` at the end instead of `st.empty()`, which wrongly accepts `"(("`.
- Pushing the opener and then comparing it with the closer (`st.back() != c`), which never matches.
- Only counting brackets (number of `(` equals number of `)`), which wrongly accepts `"([)]"` and `")("`. Order matters, not just counts.

## 12. Pattern
**Stack for nested / most-recent matching.** Whenever something must be closed or undone in reverse order of how it was opened (brackets, HTML tags, undo history, function calls), think stack.

Related problems: 155. Min Stack, 150. Evaluate Reverse Polish Notation, 22. Generate Parentheses, 1249. Minimum Remove to Make Valid Parentheses, 739. Daily Temperatures (monotonic stack).

## 13. Memory trick
**"Odd? Out. Open? Push its partner. Close? Must match the top."**

Picture a pile of name-tagged plates in a hostel mess. Every opening bracket puts a plate on top with its partner's name on it (`(` writes "`)`"). Every closing bracket walks up and must find **its own name** on the top plate. If the pile is empty, or the name is wrong, the mess manager blows the whistle: invalid! And if an odd number of people showed up, the manager doesn't even open the mess, because someone is sure to be left without a partner.

## 14. Interview takeaway
How to talk through it out loud:
- **Restate and confirm:** "Every opener needs a same-type closer, closed in the right order. Is the input only these six characters? Can it be empty?"
- **Give the brute force:** "I could repeatedly delete adjacent pairs like `()` until nothing changes. That works, but it's O(n²)."
- **Spot the waste:** "Each pass rescans the whole string. But at any moment, the only bracket that can legally close next is the most recently opened one."
- **Give the improvement:** "That's last-in-first-out, so a stack fits. I push the closer I expect, so matching is one comparison. O(n) time, O(n) space."
- **Mention the practical speed-ups:** odd-length early exit, `string` as a contiguous stack, and `reserve()` to avoid resizing.
- **Edge cases:** closer with an empty stack (`"]"`), leftover openers (`"(("`), wrong nesting (`"([)]"`), odd length.
- **What interviewers look for:** recognising "most recent" means stack, and remembering both failure cases (empty stack and leftovers). The "push the expected closer" trick is a neat detail that shows you think about making code simpler, not just correct.
