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
- If more than half the string is now waiting to be closed, there aren't enough characters left to close them all, so return `false`.
- Closing bracket: it must be exactly the bracket on top of the stack. If the stack is empty or the top is different, return `false`. If it matches, pop it off.
- At the end, the string is valid only if the stack is empty (nothing left waiting).

Storing the expected closer turns the long "which opener matches this closer?" check into one simple comparison: `st.back() != c`. The "more than half" check means the stack never holds more than half the string, which keeps memory small and rejects strings like `"(((((((("` early.

Analogy: a pile of plates where each plate has the name of the person who must collect it written on it. When someone comes to collect, they can only take the **top** plate, and it must have their name.

## 5. Key concepts
- **Stack (LIFO):** a "last in, first out" container. You can only add to, look at, or remove from the top. It helps because brackets close in reverse order of opening, which is exactly LIFO. Everyday analogy: a stack of chapatis in a dabba. The last one put in is the first one you take out.
- **`string` used as a stack:** `std::string` has `push_back()`, `back()` and `pop_back()`, so it works as a stack of characters. It helps because it keeps characters in one continuous block of memory, which is faster and lighter than `std::stack<char>` (built on `deque`, which allocates memory in big chunks). Analogy: a single long shelf instead of several cupboards.
- **Pass by `const` reference (`const string&`):** avoids copying the whole input string when the function is called, saving time and memory.
- **Push the expected closer:** we store what we are waiting for, not what we saw. It helps because matching becomes a single equality check.
- **Odd-length shortcut:** every valid string is made of pairs, so its length must be even.
- **Half-length cap:** if more than `n / 2` brackets are open, even closing every remaining character can't balance them. It helps because the stack never grows past half the input, and hopeless strings are rejected early. We don't `reserve()` space up front, because most strings never need the worst-case size.
- **Nesting:** `([])` is like Russian dolls. The innermost doll must close before the outer one. A stack naturally tracks "what's innermost right now".

## 6. Code
```cpp
class Solution {
public:
    bool isValid(const string& s) {
        if (s.size() % 2 != 0) return false;    // odd length can never match
        string st;                              // string used as a small stack
        for (char c : s) {
            if (c == '(') st.push_back(')');    // push the closer we expect
            else if (c == '{') st.push_back('}');
            else if (c == '[') st.push_back(']');
            else {
                if (st.empty() || st.back() != c) return false;
                st.pop_back();
                continue;
            }
            if (st.size() > s.size() / 2) return false;  // too many open to ever close
        }
        return st.empty();
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer in a class called `Solution`.
- `public:`: makes the function usable from outside the class, so LeetCode can call it.
- `bool isValid(const string& s) {`: takes the bracket string by `const` reference (no copy, no changes) and returns true or false.
- `if (s.size() % 2 != 0) return false;`: `%` gives the remainder after dividing by 2. A remainder of 1 means odd length, which can never be fully paired.
- `string st;`: an empty string that we use as our stack of expected closing brackets.
- `for (char c : s) {`: goes through each character of the string, calling it `c`.
- `if (c == '(') st.push_back(')');`: an opening round bracket, so we now expect a `)`. Push it on top.
- `else if (c == '{') st.push_back('}');`: same for curly brackets.
- `else if (c == '[') st.push_back(']');`: same for square brackets.
- `else {`: otherwise `c` is a closing bracket.
- `if (st.empty() || st.back() != c) return false;`: if nothing is waiting, or the bracket we expected on top isn't this one, the string is invalid. C++ checks `st.empty()` first, so `st.back()` never runs on an empty string.
- `st.pop_back();`: it matched, so remove that expected closer from the top.
- `continue;`: jump straight to the next character. A closing bracket only makes the stack smaller, so the size check below isn't needed for it.
- `}`: closes the `else`.
- `if (st.size() > s.size() / 2) return false;`: we only reach this line after pushing an opener. If more than half the string is now waiting to be closed, it can't possibly balance.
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
| Stack of expected closers (our code) | O(n) | O(n / 2) at most, thanks to the half-length cap |

The big-O is the same as a normal `stack<char>` solution. The contiguous string stack, the `const` reference, the odd-length check and the half-length cap make it faster and lighter in practice.

## 10. Tricky parts
- **Check `empty()` before `back()`.** Calling `back()` on an empty string is undefined behaviour and can crash. Putting `st.empty()` first in the `||` makes C++ skip `back()` when the stack is empty (this is called short-circuit evaluation).
- **The `continue` matters.** Without it, the half-length check would also run after a pop. That's harmless but pointless work.
- **Leftover closers.** A string like `"(("` never triggers a `return false` inside the loop (2 open is not more than 4 / 2), so the final `st.empty()` check is essential.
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
- **Mention the practical speed-ups:** odd-length early exit, `string` as a contiguous stack, a `const` reference so the input isn't copied, and the half-length cap that keeps the stack small.
- **Edge cases:** closer with an empty stack (`"]"`), leftover openers (`"(("`), wrong nesting (`"([)]"`), odd length.
- **What interviewers look for:** recognising "most recent" means stack, and remembering both failure cases (empty stack and leftovers). The "push the expected closer" trick is a neat detail that shows you think about making code simpler, not just correct.
