# 232. Implement Queue using Stacks (Easy)

## 1. Problem in simple words
Build a **queue** (first in, first out, like a line at a ticket counter) using only **stacks** (last in, first out, like a pile of plates). You must support:
- `push(x)`: add `x` to the back of the queue.
- `pop()`: remove and return the front item.
- `peek()`: return the front item without removing it.
- `empty()`: say whether the queue has no items.

You may only use stack moves: push to top, look at top, pop from top, size, and is-empty.

## 2. Example
```
push(1)   queue: [1]
push(2)   queue: [1, 2]
peek()    → 1   (front is 1)
pop()     → 1   queue: [2]
empty()   → false
```

## 3. Brute force
Use one main stack. To reach the bottom item (the front of the queue), pour everything into a helper stack, take the bottom item, then pour everything back. Do this on **every** `pop` and `peek`.

Steps for `pop()`:
- Move all items from `s` to `tmp` (now the oldest is on top of `tmp`).
- Take the top of `tmp`; that's the answer.
- Move all items from `tmp` back to `s`.

```cpp
int pop() {
    while (!s.empty()) { tmp.push_back(s.back()); s.pop_back(); }
    int x = tmp.back(); tmp.pop_back();
    while (!tmp.empty()) { s.push_back(tmp.back()); tmp.pop_back(); }
    return x;
}
```
- `while (!s.empty()) { tmp.push_back(s.back()); s.pop_back(); }`: move items one by one from `s` to `tmp`. Pouring a stack into another flips the order, so the oldest item ends up on top of `tmp`.
- `int x = tmp.back(); tmp.pop_back();`: read the top of `tmp` (the oldest item) and remove it.
- `while (!tmp.empty()) { s.push_back(tmp.back()); tmp.pop_back(); }`: pour everything back so `s` looks like before (minus the removed item).
- `return x;`: give back the front item.

**Why it's slow:** every `pop` or `peek` moves every item twice, so each one costs O(n). If you do `n` pops, the total is O(n²).

Analogy: you keep exam papers in one pile, newest on top. Each time the teacher wants the oldest paper, you lift the whole pile onto the next desk, take the bottom one, then carry the whole pile back. Then the teacher asks again, and you lift it all again.

## 4. Optimized logic
**Use two stacks with fixed jobs, and only pour when you have to.**
- `in`: every new item goes here.
- `out`: items leave from here. Its top is always the oldest item.

Steps:
- `push(x)`: put `x` on top of `in`. Done.
- `pop()` / `peek()`: if `out` is empty, pour **all** of `in` into `out` (this flips them, so the oldest is on top). Then use the top of `out`.
- If `out` is **not** empty, don't pour. Its top is already the oldest item, because everything in `in` is newer than everything in `out`.
- `empty()`: the queue is empty only when both stacks are empty.

Why this helps:
- **Runtime:** each item is moved from `in` to `out` at most **once** in its whole life. So over many operations, each operation costs O(1) on average. This is called **amortized O(1)**.
- **Memory:** every item lives in exactly one of the two stacks, so total memory is O(n) for n items, which is the least any queue can use.
- **`vector` as the stack:** `std::stack` sits on top of a `deque` by default, which allocates memory in blocks. A `vector` with `push_back`, `back` and `pop_back` is still a stack (we only touch the top), but it keeps items in one block of memory. That's usually faster and lighter on LeetCode.

Analogy: a bakery with two trays. New buns go onto the "in" tray. Customers are served from the "out" tray. Only when the "out" tray is empty does the baker flip the whole "in" tray onto it, which puts the oldest buns on top. Each bun is flipped once, not every time someone buys one.

## 5. Key concepts
- **Queue (FIFO) vs stack (LIFO):** FIFO means first in, first out (a ticket line). LIFO means last in, first out (a pile of plates). The challenge is to get FIFO behaviour from LIFO parts.
- **Pouring flips order:** moving every item from one stack to another reverses them. Reversing a LIFO order gives FIFO order. Analogy: flip a pile of plates upside down and the bottom plate is now on top.
- **Lazy transfer (only when `out` is empty):** we delay work until we really need it. Pouring while `out` still has items would put newer items on top of older ones and break the order. Analogy: you only open a new box of chocolates when the current box is finished.
- **Amortized O(1):** some single calls are slow (a big pour), but the total work over all calls is small, because each item is poured only once. Averaged out, each call is O(1). Analogy: you pay a big bill once a month, but per day it's a small amount.
- **`vector` used as a stack:** `push_back` = push, `back()` = top, `pop_back()` = pop, `empty()` = is-empty. These are exactly the allowed stack moves.
- **Private helper function:** `refill()` sits above `public:`, so it's private. LeetCode can't call it, but our own functions can. It stops us from writing the same pouring code twice.

## 6. Code
```cpp
class MyQueue {
    vector<int> in, out;                 // two stacks: new items go to in, old items leave from out

    void refill() {                      // only when out is empty, pour in into out (reverses order)
        if (out.empty()) {
            while (!in.empty()) {
                out.push_back(in.back());
                in.pop_back();
            }
        }
    }

public:
    MyQueue() {}

    void push(int x) {
        in.push_back(x);                 // O(1)
    }

    int pop() {
        refill();
        int x = out.back();              // top of out = oldest item
        out.pop_back();
        return x;
    }

    int peek() {
        refill();
        return out.back();
    }

    bool empty() {
        return in.empty() && out.empty();
    }
};
```

## 7. Code explanation, line by line
- `class MyQueue {`: LeetCode creates an object of this class and calls its functions in order.
- `vector<int> in, out;`: our two stacks. They're declared before `public:`, so they're private. `in` takes new items; `out` gives old items.
- (empty line): just spacing for readability.
- `void refill() {`: a private helper. It returns nothing; its job is to make sure `out` has the oldest item on top.
- `if (out.empty()) {`: only pour when `out` has nothing left. If `out` still has items, its top is already the oldest, so we do nothing.
- `while (!in.empty()) {`: keep going until `in` is empty, so all items get moved.
- `out.push_back(in.back());`: copy the top of `in` onto `out`.
- `in.pop_back();`: remove that item from `in`, so it's now only in `out`.
- `}`: end of the `while` loop.
- `}`: end of the `if`.
- `}`: end of `refill`.
- (empty line): spacing.
- `public:`: everything below can be called by LeetCode.
- `MyQueue() {}`: the constructor. The two vectors already start empty, so there's nothing to do. LeetCode calls this once when it creates the queue.
- `void push(int x) {`: add a new item to the back of the queue.
- `in.push_back(x);`: put it on top of `in`. O(1).
- `}`: end of `push`.
- `int pop() {`: remove and return the front item.
- `refill();`: make sure the oldest item is on top of `out`.
- `int x = out.back();`: read the top of `out`, which is the front of the queue.
- `out.pop_back();`: remove it.
- `return x;`: give it back.
- `}`: end of `pop`.
- `int peek() {`: look at the front without removing it.
- `refill();`: same preparation as `pop`.
- `return out.back();`: the top of `out` is the front item.
- `}`: end of `peek`.
- `bool empty() {`: is the queue empty?
- `return in.empty() && out.empty();`: items can be in either stack, so the queue is empty only when **both** are empty. `&&` means "and".
- `}`: end of `empty`.
- `};`: end of the class.

## 8. Dry run
`push(1), push(2), peek(), pop(), push(3), pop(), pop(), empty()`

| Call | in (bottom → top) | out (bottom → top) | Returns | Note |
|---|---|---|---|---|
| push(1) | [1] | [] | | |
| push(2) | [1, 2] | [] | | |
| peek() | [] | [2, 1] | 1 | out was empty, so pour: 2 then 1 land on out; top is 1 |
| pop() | [] | [2] | 1 | out not empty, no pour |
| push(3) | [3] | [2] | | 3 waits in `in` |
| pop() | [3] | [] | 2 | out still had 2, so no pour; 3 stays behind |
| pop() | [] | [3] | 3 | out empty, pour 3 over |
| empty() | [] | [] | true | both empty |

Notice item 3 was never put above item 2. That's why we only pour when `out` is empty.

## 9. Complexity
| Version | push | pop / peek | Extra space | Why |
|---|---|---|---|---|
| Brute force (pour every time) | O(1) | O(n) each | O(n) | every pop moves all items twice |
| Optimized (lazy two stacks) | O(1) | O(1) amortized, O(n) worst single call | O(n) | each item moves from `in` to `out` once |

`empty()` is O(1) in both. The space O(n) is just the items themselves; no version can do better. No real time-vs-memory trade-off here.

## 10. Tricky parts
- **Don't pour while `out` has items:** doing so would put newer items on top of older ones and the queue order breaks.
- **`empty()` must check both stacks:** after a few pushes and no pops, everything is in `in` and `out` is empty, but the queue is not empty.
- **One slow call is fine:** a single `pop` can move many items. The "follow-up" in the problem asks for amortized O(1), and this design gives exactly that.

## 11. Common mistakes
- Pouring back from `out` to `in` after each pop (that's the brute force again).
- Checking only `out.empty()` in `empty()`.
- Calling `out.back()` without calling `refill()` first, which reads from an empty vector and crashes. (The problem promises pop/peek are only called on a non-empty queue, so after `refill()` `out` is never empty.)
- Writing the pour loop separately in `pop` and `peek` and forgetting to update one of them. The helper avoids that.

## 12. Pattern
**Two stacks to reverse order / lazy transfer (amortized analysis).** One structure collects, the other serves, and work is moved over only when needed.

Other problems that use it:
- 225. Implement Stack using Queues (the mirror problem)
- 155. Min Stack (a stack with a helper stack, from Day 3)
- 641. Design Circular Deque
- 1670. Design Front Middle Back Queue
- Problems that ask for "amortized O(1)" design, like 901. Online Stock Span

## 13. Memory trick
**"In tray, out tray, flip only when out runs dry."**

Picture an office desk with two trays. New letters go into the "IN" tray, piling up with the newest on top. You only answer letters from the "OUT" tray. When "OUT" is empty, you lift the whole "IN" pile and flip it upside down onto "OUT", so the oldest letter is now on top. You never flip while "OUT" still has letters.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need a FIFO queue built from LIFO stacks, with push, pop, peek and empty. Are pop and peek always called on a non-empty queue?" (Yes, in this problem.)
2. **Brute force:** "With one stack, to reach the oldest item I'd pour everything into a helper and back on every pop. That makes pop O(n)."
3. **Spot the waste:** "The pour reverses the order, which is exactly what I want. The waste is pouring it back. If I just leave the reversed items in the second stack, they're already in queue order."
4. **The improvement:** "So I keep two stacks: `in` for pushes and `out` for pops. When `out` is empty, I pour all of `in` into it. Each item moves at most once, so every operation is amortized O(1), and memory is O(n)."
5. **Edge cases:** "Pushing after some pops: new items wait in `in` until `out` is empty, so order is kept. `empty()` checks both stacks. Many pushes then one pop: that pop is O(n), but it pays for all the later pops."
6. **What interviewers look for:** a clear explanation of why lazy pouring keeps the order right; the word **amortized** used correctly, with the "each item moves once" argument; and clean code with a helper instead of copy-pasted loops. A good extra point: "I used `vector` as the stack because it's contiguous and has less overhead than `std::stack` on a `deque`, and I only use top operations, so it's still a stack."
