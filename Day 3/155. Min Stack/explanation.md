# 155. Min Stack (Medium)

## 1. Problem in simple words
Build your own stack (last in, first out, like a pile of plates) with four actions:
- `push(value)`: put a value on top,
- `pop()`: remove the top value,
- `top()`: look at the top value,
- `getMin()`: tell the **smallest value currently in the stack**.

Every action must be **O(1)**, meaning instant, no matter how big the stack gets. `pop`, `top` and `getMin` are never called on an empty stack.

## 2. Example
```
push(-2)   stack: [-2]
push(0)    stack: [-2, 0]
push(-3)   stack: [-2, 0, -3]
getMin()   → -3
pop()      stack: [-2, 0]
top()      → 0
getMin()   → -2
```
The tricky part: after we pop -3, the minimum must "go back" to -2 instantly.

## 3. Brute force
Keep a normal stack, and when `getMin()` is called, scan the whole stack for the smallest value.

Steps:
- `push`, `pop`, `top`: normal vector operations.
- `getMin`: loop over all values and return the smallest.

```cpp
vector<int> st;
void push(int value) { st.push_back(value); }
void pop() { st.pop_back(); }
int top() { return st.back(); }
int getMin() { return *min_element(st.begin(), st.end()); }
```
- `vector<int> st;`: the stack's values; the end of the vector is the top.
- `push`: add to the end.
- `pop`: remove from the end.
- `top`: read the last element.
- `getMin`: `min_element` walks all elements and returns an iterator (a pointer-like thing) to the smallest; `*` reads its value.

**Why it's slow:** `getMin` is O(n). With up to 30,000 calls, a stack of 15,000 values and many `getMin` calls, that's hundreds of millions of steps. It also breaks the problem's O(1) rule.

Analogy: a pile of exam papers, and every time the principal asks "what's the lowest score in the pile?", you go through every paper again.

## 4. Optimized logic
**Keep a second stack that remembers the minimum at each moment.**

Key idea: a stack only changes at the top. So the minimum only changes when we push a new smaller value, and only "goes back" when that value is popped. We can remember the history of minimums in a second stack.

Steps:
- Two vectors: `st` holds all values; `mins` holds the minimums in the order they appeared.
- `push(value)`: push to `st`. If `mins` is empty or `value <= mins.back()`, it's a new (or tied) minimum: push it to `mins` too.
- `pop()`: if the value leaving `st` equals `mins.back()`, the current minimum is leaving, so pop `mins` too. Then pop `st`.
- `top()`: `st.back()`.
- `getMin()`: `mins.back()`.

Why `<=` and not `<`: if we push -3 twice, both copies must be recorded. Otherwise, popping the first -3 would remove the only -3 from `mins` even though another -3 is still in the stack.

Why this helps:
- **Runtime:** every action is a single push/pop/read at the end of a vector: O(1).
- **Memory:** `mins` only stores values that were a new minimum, not one entry per push. A common alternative stores a pair `(value, min)` for every push, which always doubles memory. Our version usually stores much less (worst case, a strictly falling sequence, it's the same).
- **`vector` instead of `std::stack`:** `std::stack` uses a `deque` underneath by default, which allocates memory in chunks and has more overhead. A `vector` keeps values in one tight block, which is faster and lighter.

Analogy: a cricket scorer keeps the main scorebook (`st`) and a small side card of "lowest score so far" (`mins`). They only write on the side card when a new lowest score appears, and cross it off when that innings is removed from the book.

## 5. Key concepts
- **Stack (LIFO, last in first out):** you can only add or remove from the top. Analogy: a pile of plates at a wedding buffet.
- **Auxiliary (helper) stack:** a second stack that tracks extra information about the main one. Here it tracks minimums. Analogy: a sticky note on the plate pile saying "the smallest plate is the third from the bottom".
- **Minimum only changes at the top:** because we never remove from the middle, the minimum before a push is still the minimum after that value is popped. That's why a history of minimums is enough.
- **Handling duplicates with `<=`:** each equal minimum gets its own entry so popping one copy doesn't lose the others.
- **`vector::back()`, `push_back()`, `pop_back()`:** read, add and remove at the end of a vector, all O(1) (push_back is O(1) on average, since the vector occasionally grows its storage).
- **Class with private data:** `st` and `mins` are written before `public:`, so they're private. Only our methods can touch them, which is good design.

## 6. Code
```cpp
class MinStack {
    vector<int> st;    // all values, top is st.back()
    vector<int> mins;  // only values that were a new minimum (or equal to it)
public:
    MinStack() {}

    void push(int value) {
        st.push_back(value);
        if (mins.empty() || value <= mins.back()) mins.push_back(value);  // new (or tied) minimum
    }

    void pop() {
        if (st.back() == mins.back()) mins.pop_back();  // the minimum is leaving
        st.pop_back();
    }

    int top() {
        return st.back();
    }

    int getMin() {
        return mins.back();
    }
};
```

## 7. Code explanation, line by line
- `class MinStack {`: the class LeetCode will create with `new MinStack()`.
- `vector<int> st;`: the main stack. Members before `public:` are private by default in a class. The end of the vector is the top of the stack.
- `vector<int> mins;`: the helper stack; its last element is always the current minimum.
- `public:`: everything below can be called by LeetCode.
- `MinStack() {}`: the constructor, run when the object is created. Both vectors start empty on their own, so there's nothing to do. (We don't `reserve()` space: we don't know how many pushes will come, and over-reserving would waste memory.)
- (empty line)
- `void push(int value) {`: add a value; returns nothing (`void`).
- `st.push_back(value);`: put the value on top of the main stack.
- `if (mins.empty() || value <= mins.back()) mins.push_back(value);`: if there's no minimum yet, or the new value is smaller than or equal to the current minimum, record it as the new minimum. `||` means "or", and it stops early, so `mins.back()` is never read on an empty `mins`.
- `}`: end of `push`.
- (empty line)
- `void pop() {`: remove the top value.
- `if (st.back() == mins.back()) mins.pop_back();`: if the value about to leave is the current minimum, remove it from `mins` too, so the previous minimum becomes current again.
- `st.pop_back();`: remove the top of the main stack.
- `}`: end of `pop`.
- (empty line)
- `int top() {`: return the top value.
- `return st.back();`: the last element of the main vector.
- `}`: end of `top`.
- (empty line)
- `int getMin() {`: return the current minimum.
- `return mins.back();`: the last element of `mins`, which is the smallest value still in the stack.
- `}`: end of `getMin`.
- `};`: end of the class, with the semicolon C++ needs.

## 8. Dry run (the example)
| Call | st | mins | Returns |
|---|---|---|---|
| push(-2) | [-2] | [-2] (empty, so add) | |
| push(0) | [-2, 0] | [-2] (0 > -2, skip) | |
| push(-3) | [-2, 0, -3] | [-2, -3] (-3 ≤ -2, add) | |
| getMin() | [-2, 0, -3] | [-2, -3] | -3 |
| pop() | [-2, 0] | [-2] (-3 was the min, pop it) | |
| top() | [-2, 0] | [-2] | 0 |
| getMin() | [-2, 0] | [-2] | -2 |

Duplicate case: push(1), push(1), pop() → `mins` was [1, 1], becomes [1]. getMin() still returns 1. With `<` instead of `<=`, `mins` would be [1], become [], and getMin() would crash.

## 9. Complexity
| Version | push | pop | top | getMin | Extra space |
|---|---|---|---|---|---|
| Brute force | O(1) | O(1) | O(1) | O(n) | none |
| Pair per element `(value, min)` | O(1) | O(1) | O(1) | O(1) | n extra ints always |
| Optimized (two vectors) | O(1) | O(1) | O(1) | O(1) | only new minimums (≤ n) |

Trade-off: the pair version is just as fast and a bit simpler, but it always doubles memory. Our version matches it on speed and usually uses less memory, so it does better on LeetCode's memory chart.

## 10. Tricky parts
- **Duplicates of the minimum:** use `<=` when pushing to `mins`.
- **Order inside `pop`:** compare `st.back()` with `mins.back()` before you pop `st`, otherwise you're comparing the wrong element.
- **Values go down to -2³¹:** don't start a "minimum" variable at `INT_MAX` and do math on it; our approach never needs a sentinel value.

## 11. Common mistakes
- Keeping one `int minVal` variable: after popping the minimum, you can't know the previous minimum.
- Using `<` and breaking on duplicates.
- Scanning the stack in `getMin` (O(n), Time Limit Exceeded risk).
- Using `std::stack<pair<int,int>>`, which works but uses the most memory of all options.

## 12. Pattern
**Stack with an auxiliary stack (tracking extra info at each level).** Also used in:
- 716. Max Stack
- 232. Implement Queue using Stacks
- 739. Daily Temperatures (monotonic stack, a cousin idea)
- 901. Online Stock Span
- 1381. Design a Stack With Increment Operation

## 13. Memory trick
**"Big book for everything, small card for each new record low."**
Picture a stack of plates with a tiny second stack of coloured plates next to it. Every time a smaller plate (or one exactly as small) goes on the main pile, you also put a coloured plate on the side pile. When that small plate leaves, its coloured twin leaves too, and the coloured plate now on top tells you the smallest plate left.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "A stack with push, pop, top and getMin, all O(1). pop/top/getMin are never called when empty. Values can be any 32-bit int, including duplicates."
2. **Brute force:** "Normal stack, scan for the min on each getMin. That's O(n) for getMin."
3. **Spot the waste:** "A stack only changes at the top, so the minimum only changes on push of a smaller value and only reverts when that value is popped. I'm rescanning information I already had."
4. **The improvement:** "Keep a second stack of minimums. Push to it when value ≤ current min, pop from it when the popped value equals the current min. Everything is O(1). It stores fewer values than the 'pair per element' version."
5. **Edge cases:** "Duplicate minimums (why I use ≤), INT_MIN and INT_MAX values, popping down to one element."
6. **What interviewers look for:** that you explain why a history of minimums is enough, handle duplicates without being told, and can compare designs (pair-per-element vs. separate min stack) in terms of memory. Bonus: mention the O(1)-extra-space trick that stores `2*value - min` encodings, and say it needs 64-bit math to avoid overflow, which is why you'd usually skip it.
