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
Use a stack of "brackets still waiting to be closed".
- Read the string from left to right.
- Opening bracket: push it on the stack. It's now waiting for its partner.
- Closing bracket: the bracket on top of the stack must be its matching opener. If the stack is empty or the top is the wrong type, return `false`. If it matches, pop it off.
- At the end, the string is valid only if the stack is empty (nothing left waiting).

Analogy: a pile of plates. Each opening bracket puts a plate on the pile. Each closing bracket must take the **top** plate, and it has to be the right colour. You can't pull a plate from the middle of the pile.

## 5. Key concepts
- **Stack (`stack<char>`):** a "last in, first out" (LIFO) container. You can only add (`push`), look at (`top`), or remove (`pop`) the top item. It helps because brackets close in reverse order of opening, which is exactly LIFO. Everyday analogy: a stack of chapatis in a dabba. The last one put in is the first one you take out.
- **Matching pairs:** each closing bracket has exactly one opener it can match. It helps because we only ever need to compare the current closer with one item, the top of the stack.
- **Nesting:** `([])` is like Russian dolls. The innermost doll must close before the outer one. A stack naturally tracks "what's innermost right now".
- **Early exit:** as soon as something is wrong, we return `false` without reading the rest.

## 6. Code
```cpp
class Solution {
public:
    bool isValid(string s) {
        stack<char> st;                     // open brackets still waiting
        for (char c : s) {
            if (c == '(' || c == '{' || c == '[') {
                st.push(c);                 // opening bracket: wait for its partner
            } else {
                if (st.empty()) {           // closing bracket with nothing open
                    return false;
                }
                char top = st.top();
                if ((c == ')' && top != '(') ||
                    (c == '}' && top != '{') ||
                    (c == ']' && top != '[')) {
                    return false;           // wrong kind of bracket
                }
                st.pop();                   // matched pair, remove it
            }
        }
        return st.empty();                  // valid only if nothing is left open
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer in a class called `Solution`.
- `public:`: makes the function usable from outside the class, so LeetCode can call it.
- `bool isValid(string s) {`: takes the bracket string and returns true or false.
- `stack<char> st;`: an empty stack that will hold opening brackets waiting for their partners.
- `for (char c : s) {`: goes through each character of the string, calling it `c`.
- `if (c == '(' || c == '{' || c == '[') {`: is this an opening bracket? `||` means "or".
- `st.push(c);`: yes, so put it on top of the stack.
- `} else {`: otherwise it's a closing bracket.
- `if (st.empty()) {`: is there nothing open to match it with?
- `return false;`: then this closer has no partner, e.g. `"]"`.
- `}`: closes that `if`.
- `char top = st.top();`: looks at (without removing) the most recently opened bracket.
- `if ((c == ')' && top != '(') ||`: closer is `)` but the top isn't `(`. `&&` means "and".
- `(c == '}' && top != '{') ||`: closer is `}` but the top isn't `{`.
- `(c == ']' && top != '[')) {`: closer is `]` but the top isn't `[`.
- `return false;`: any of those three means a wrong-type match, so invalid.
- `}`: closes that `if`.
- `st.pop();`: the pair matched, so remove the opener from the stack.
- `}`: closes the `else`.
- `}`: closes the `for` loop.
- `return st.empty();`: if any openers are still waiting, e.g. `"(("`, it's invalid. Empty stack means everything matched.
- `}`: closes the function.
- `};`: closes the class.

## 8. Dry run (`s = "([)]"`)
| Step | c | Type | Stack before | Action | Stack after |
|------|---|------|--------------|--------|-------------|
| 1 | ( | open | [] | push | [ ( ] |
| 2 | [ | open | [ ( ] | push | [ (, [ ] |
| 3 | ) | close | [ (, [ ] | top is `[`, but we need `(` | return `false` |

Answer: `false`. The `[` opened after `(`, so it must close first.

Quick second run, `s = "([])"`: push `(`, push `[`, `]` matches `[` → pop, `)` matches `(` → pop, stack empty → `true`.

## 9. Time and space complexity
| Approach | Time | Extra space |
|----------|------|-------------|
| Repeated delete (brute force) | O(n²) | O(n) for the string copy |
| Stack (our code) | O(n) | O(n) in the worst case, e.g. `"(((((("` |

## 10. Tricky parts
- **Check `empty()` before `top()`.** Calling `top()` on an empty stack is undefined behaviour and can crash.
- **Leftover openers.** A string like `"(("` never triggers a `return false` inside the loop, so the final `st.empty()` check is essential.
- **Odd length shortcut.** A string with an odd number of characters can never be valid. You can add `if (s.size() % 2) return false;` at the start as a small speed-up.

## 11. Common mistakes
- Forgetting the empty-stack check, which crashes on input like `"]"`.
- Returning `true` at the end instead of `st.empty()`, which wrongly accepts `"(("`.
- Only counting brackets (number of `(` equals number of `)`), which wrongly accepts `"([)]"` and `")("`. Order matters, not just counts.
- Mixing up `&&` and `||` in the matching condition.

## 12. Pattern
**Stack for nested / most-recent matching.** Whenever something must be closed or undone in reverse order of how it was opened (brackets, HTML tags, undo history, function calls), think stack.

Related problems: 155. Min Stack, 150. Evaluate Reverse Polish Notation, 22. Generate Parentheses, 1249. Minimum Remove to Make Valid Parentheses, 739. Daily Temperatures (monotonic stack).

## 13. Memory trick
**"Last opened, first closed: the plate pile rule."**

Picture a pile of coloured plates in a hostel mess: red for `(`, blue for `[`, green for `{`. Every opening bracket puts a plate on top. Every closing bracket must lift the **top** plate, and the colours must match. If you reach for a plate and the pile is empty, or the colour is wrong, the mess manager blows the whistle: invalid! At the end, the table must be completely clear.

## 14. Interview takeaway
How to talk through it out loud:
- **Restate and confirm:** "Every opener needs a same-type closer, closed in the right order. Is the input only these six characters? Can it be empty?"
- **Give the brute force:** "I could repeatedly delete adjacent pairs like `()` until nothing changes. That works, but it's O(n²)."
- **Spot the waste:** "Each pass rescans the whole string. But at any moment, the only bracket that can legally close next is the most recently opened one."
- **Give the improvement:** "That's last-in-first-out, so a stack fits perfectly. Push openers, pop on a matching closer. O(n) time, O(n) space."
- **Edge cases:** closer with an empty stack (`"]"`), leftover openers (`"(("`), wrong nesting (`"([)]"`), odd length.
- **Clean code tip:** mention you could store the pairs in a small map (`')' → '('`) to avoid the long `if`, which scales better if more bracket types are added.
- **What interviewers look for:** recognising "most recent" means stack, and remembering both failure cases (empty stack and leftovers). Saying why counting alone fails is a strong signal.
