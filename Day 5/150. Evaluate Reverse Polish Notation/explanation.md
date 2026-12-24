# 150. Evaluate Reverse Polish Notation (Medium)

## 1. Problem in simple words
You get a list of strings `tokens` that describes a maths expression in **Reverse Polish Notation (RPN)**. In RPN, the operator comes **after** its two numbers: `3 4 +` means `3 + 4`. Work out the answer and return it as an `int`.
- Operators are `+`, `-`, `*` and `/`.
- Division cuts off the decimal part toward zero (`7 / -2` is `-3`).
- The expression is always valid, there's no division by zero, and every result fits in 32 bits.

## 2. Example
- `["2", "1", "+", "3", "*"]` → `(2 + 1) * 3` = `9`.
- `["4", "13", "5", "/", "+"]` → `4 + (13 / 5)` = `4 + 2` = `6`.
- `["10","6","9","3","+","-11","*","/","*","17","+","5","+"]` → `22`.

## 3. Brute force
Repeatedly scan the list for the first operator, combine it with the two numbers just before it, replace those three tokens with the result, and start again from the beginning, until one token is left.

Steps:
- Copy `tokens` into a working list `t`.
- While `t` has more than one item: find the first operator at position `i`; compute `t[i-2] op t[i-1]`; erase `t[i-1]` and `t[i]`; write the result into `t[i-2]`.
- Return the last number.

```cpp
vector<string> t = tokens;
while (t.size() > 1) {
    int i = 0;
    while (t[i].size() != 1 || isdigit(t[i][0])) i++;
    int a = stoi(t[i - 2]), b = stoi(t[i - 1]);
    char op = t[i][0];
    int r = op == '+' ? a + b : op == '-' ? a - b : op == '*' ? a * b : a / b;
    t.erase(t.begin() + i - 1, t.begin() + i + 1);
    t[i - 2] = to_string(r);
}
return stoi(t[0]);
```
- `vector<string> t = tokens;`: a copy we can change.
- `while (t.size() > 1) {`: keep going until only the final answer is left.
- `int i = 0; while (t[i].size() != 1 || isdigit(t[i][0])) i++;`: walk from the start to the first operator (a one-character token that isn't a digit).
- `int a = stoi(t[i - 2]), b = stoi(t[i - 1]);`: the two numbers right before it. `stoi` turns a string like `"-11"` into the int `-11`.
- `char op = t[i][0];`: the operator character.
- `int r = ...`: work out the result with a chain of `? :` (short if-else).
- `t.erase(t.begin() + i - 1, t.begin() + i + 1);`: remove the second number and the operator.
- `t[i - 2] = to_string(r);`: replace the first number with the result, turned back into a string.
- `return stoi(t[0]);`: the last token is the answer.

**Why it's slow:** each round scans from the start and `erase` shifts everything after it, so each round costs O(n), and there are about n/2 rounds. Total O(n²). It also keeps turning numbers into strings and back.

Analogy: a cashier who, after adding each item, goes back to the start of the receipt and reads it all again from the top.

## 4. Optimized logic
**Use a stack of numbers, reading tokens once from left to right.**

Steps:
- If the token is a number, push it onto the stack.
- If the token is an operator, the top of the stack is the **right** number (`b`) and the one under it is the **left** number (`a`). Pop `b`, combine `a op b`, and store the result where `a` was.
- After the last token, the only number on the stack is the answer.

Why this works: in RPN, an operator always applies to the two most recent values that haven't been used yet. "Most recent" is exactly what a stack's top gives you.

Why the details help:
- **Runtime:** each token is handled once with O(1) work, so O(n) total.
- **`vector<int>` as the stack:** it stores ints in one block of memory, which is faster and lighter than `std::stack` (built on `deque`).
- **`reserve(tokens.size() / 2 + 1)`:** a valid RPN expression with `n` tokens has `(n + 1) / 2` numbers, and the stack can never hold more than that. Reserving exactly this upper bound means the vector never has to grow and copy itself, and we don't over-reserve memory we'll never use.
- **`int& a = st.back();`:** instead of popping `a` and pushing the result back, we change the top in place. That's one pop instead of two pops and one push.
- **`switch` on the operator character:** a single jump to the right case, instead of comparing whole strings like `t == "+"`.
- **`const string& t`:** reads each token without copying the string.

Analogy: a stack of plates, each with a number written on it. A number arrives: put a plate on top. An operator arrives: take the top plate (right number), look at the plate under it (left number), write the answer on that plate, and throw away the top one. At the end, one plate is left, and it has the answer.

## 5. Key concepts
- **Reverse Polish (postfix) notation:** operators come after their operands, so no brackets are ever needed. `3 4 + 2 *` means `(3 + 4) * 2`. Analogy: a recipe that says "take flour, take water, mix" instead of "mix (flour and water)".
- **Stack (LIFO):** last in, first out. The newest item is always on top. It fits RPN because each operator uses the newest unused values. Analogy: a pile of plates.
- **Order of operands matters for `-` and `/`:** the top of the stack is the **second** number. For `["5", "3", "-"]`, `b = 3`, `a = 5`, and the answer is `5 - 3 = 2`, not `3 - 5`.
- **Telling numbers from operators:** an operator is a token of length 1 that isn't a digit. `"-11"` is a number (length 3); `"-"` alone is an operator. `isdigit(c)` is true for `'0'` to `'9'`.
- **Reference (`int&`):** `a` becomes another name for the stack's top slot, so `a += b` changes the stack directly.
- **Truncating division:** in C++, `/` on ints already rounds toward zero (`-7 / 2` is `-3`), which is exactly what the problem wants. No extra code needed.
- **`reserve()`:** sets aside memory in advance so later `push_back` calls don't need to reallocate. It doesn't change the size, only the capacity.

## 6. Code
```cpp
class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        vector<int> st;                              // vector used as a stack
        st.reserve(tokens.size() / 2 + 1);           // the stack never holds more than this
        for (const string& t : tokens) {
            if (t.size() == 1 && !isdigit(t[0])) {   // "+", "-", "*" or "/"
                int b = st.back();                   // right operand is on top
                st.pop_back();
                int& a = st.back();                  // left operand: change it in place
                switch (t[0]) {
                    case '+': a += b; break;
                    case '-': a -= b; break;
                    case '*': a *= b; break;
                    default:  a /= b; break;         // C++ division already truncates toward zero
                }
            } else {
                st.push_back(stoi(t));               // a number, maybe negative like "-11"
            }
        }
        return st.back();
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable by LeetCode.
- `int evalRPN(vector<string>& tokens) {`: returns the answer as an `int`. `&` means we read LeetCode's list without copying all the strings.
- `vector<int> st;`: our stack of numbers, using a vector: `push_back` = push, `back()` = top, `pop_back()` = pop.
- `st.reserve(tokens.size() / 2 + 1);`: set aside space for the most numbers the stack can ever hold, so it never has to grow. With 5 tokens, at most 3 numbers.
- `for (const string& t : tokens) {`: visit each token in order. `const` means we won't change it, `&` means no copy.
- `if (t.size() == 1 && !isdigit(t[0])) {`: true only for `+`, `-`, `*`, `/`. Checking the length first means `"-11"` (length 3) is treated as a number.
- `int b = st.back();`: the top of the stack is the right-hand number.
- `st.pop_back();`: remove it from the stack.
- `int& a = st.back();`: the new top is the left-hand number. `&` makes `a` refer to that slot itself, so changing `a` changes the stack.
- `switch (t[0]) {`: jump to the case matching the operator character.
- `case '+': a += b; break;`: add. `break` stops the switch from running the next case.
- `case '-': a -= b; break;`: subtract, left minus right.
- `case '*': a *= b; break;`: multiply.
- `default:  a /= b; break;`: the only other possibility is `/`. C++ int division already truncates toward zero.
- `}`: end of the `switch`.
- `} else {`: otherwise, the token is a number.
- `st.push_back(stoi(t));`: turn the string into an int (it handles a leading `-`) and push it.
- `}`: end of the `if / else`.
- `}`: end of the `for` loop.
- `return st.back();`: a valid expression leaves exactly one number, the answer.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`["4", "13", "5", "/", "+"]`)
| Token | Kind | Action | Stack after (bottom → top) |
|---|---|---|---|
| "4" | number | push 4 | [4] |
| "13" | number | push 13 | [4, 13] |
| "5" | number | push 5 | [4, 13, 5] |
| "/" | operator | b = 5, a = 13, a = 13 / 5 = 2 | [4, 2] |
| "+" | operator | b = 2, a = 4, a = 4 + 2 = 6 | [6] |

Return `6`.

## 9. Complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (find, replace, rescan) | O(n²) | O(n) | each round rescans and shifts the list |
| Optimized (stack) | O(n) | O(n) | one pass; the stack holds at most (n+1)/2 numbers |

The stack's O(n) memory can't be avoided in general (an expression can push many numbers before the first operator). We keep it small by storing `int`s instead of strings and by reserving exactly the most it can ever need.

## 10. Tricky parts
- **Negative numbers vs minus sign:** `"-"` is an operator, but `"-3"` is a number. Checking `t.size() == 1` first sorts this out.
- **Operand order:** pop the right operand first. Getting this backwards breaks `-` and `/` while `+` and `*` still look fine, so test with subtraction.
- **Division toward zero:** C++ does this already for ints. In Python, `//` rounds down instead, which would be wrong for negative results.

## 11. Common mistakes
- Checking `isdigit(t[0])` alone to spot numbers: `"-11"` starts with `-`, so it would be treated as an operator.
- Computing `b - a` or `b / a` (wrong order).
- Comparing strings with `if (t == "+")` four times. It works, but it's slower than looking at one character.
- Using `long long` everywhere "just in case". The problem promises 32-bit results, so `int` is correct and uses half the memory.

## 12. Pattern
**Stack for expression evaluation.** Whenever something must be combined with "the most recent unfinished thing", think stack.

Other problems that use it:
- 20. Valid Parentheses (Day 1)
- 155. Min Stack (Day 3)
- 224. Basic Calculator
- 227. Basic Calculator II
- 682. Baseball Game (a gentle warm-up of the same idea)

## 13. Memory trick
**"Numbers go on the pile; an operator eats the top two and puts back one."**

Picture a hungry robot standing next to a pile of numbered plates. Every time a number arrives, it's put on the pile. Every time an operator arrives, the robot grabs the top two plates, crunches them together using the operator (remembering that the bottom plate goes first), and puts one new plate with the answer back on top. When the tokens run out, one plate is left: that's the answer.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Tokens are in postfix order; I evaluate them with integer division truncating toward zero. The input is always valid and there's no division by zero, right? And results fit in 32 bits?"
2. **Brute force:** "I could repeatedly find the first operator, replace it and its two numbers with the result, and rescan. That's O(n²)."
3. **Spot the waste:** "Rescanning is pointless. An operator always uses the two most recent unused values, so I just need to remember values in order and grab the newest ones. That's a stack."
4. **The improvement:** "Push numbers; on an operator, pop the right operand, apply it to the new top, and store the result there. One pass, O(n) time, O(n) space for the stack."
5. **Edge cases:** "A single number token: it's pushed and returned. Negative numbers: I tell them apart from minus by length. Subtraction and division: the top is the right operand. Negative division: C++ already truncates toward zero."
6. **What interviewers look for:** that you pick a stack quickly and can say why; that you get the operand order right; that you handle `"-11"` vs `"-"`; and that you know the division rule. A nice extra: "I used `vector<int>` as the stack and reserved (n+1)/2 slots, because a valid expression never holds more numbers than that."
