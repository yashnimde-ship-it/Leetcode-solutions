# 217. Contains Duplicate (Easy)

## 1. Problem in simple words
You get a list of numbers called `nums`. Answer one yes/no question: does any number appear **more than once**? Return `true` if some number repeats, and `false` if every number is different.

## 2. Example
- `nums = [1, 2, 3, 1]` → `true`, because 1 shows up twice.
- `nums = [1, 2, 3, 4]` → `false`, because all four numbers are different.
- `nums = [1, 1, 1, 3, 3, 4, 3, 2, 4, 2]` → `true`, because many numbers repeat.

## 3. Brute force
The simplest idea: compare every number with every number after it. If any two are equal, we found a duplicate.

Steps:
- Pick the first number and compare it with every number after it.
- Pick the second number and compare it with every number after it.
- Keep going. If any pair is equal, return `true`.
- If no pair matched, return `false`.

```cpp
for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
        if (nums[i] == nums[j])
            return true;
return false;
```
- `for (int i = 0; i < n; i++)`: the outer loop picks the first number of each pair.
- `for (int j = i + 1; j < n; j++)`: the inner loop starts right after `i`, so we never compare a number with itself and never check the same pair twice.
- `if (nums[i] == nums[j])`: are these two numbers the same?
- `return true;`: yes, so there is a duplicate and we can stop.
- `return false;`: both loops finished without finding a match, so every number is unique.

**Why it's slow:** with `n` numbers this makes about `n × n / 2` comparisons. LeetCode allows up to 1,00,000 numbers, which is about 5 billion comparisons, far too slow.

Analogy: imagine checking whether two students in a class of 60 share a birthday by asking every student to compare with every other student one by one. That's 1,770 conversations for just 60 people.

## 4. Optimized logic
Keep a "seen" register. Walk through the list once. For each number:
- If it's already in the register, we've seen it before, so return `true`.
- If not, write it in the register and move on.

If we reach the end without a repeat, return `false`.

Analogy: a security guard at the college gate with a register of ID numbers. When a student walks in, the guard checks the register. If that ID is already written there, someone has entered twice. If not, the guard writes it down. One glance per student.

## 5. Key concepts
- **Hash set (`unordered_set`):** a collection that stores unique values and can answer "is this value inside?" in about the same time no matter how big it gets (O(1) on average). It helps because "have I seen this before?" is exactly the question we ask for every number. Everyday analogy: your phone's contact search. You type a name and it appears instantly, without scrolling through all contacts.
- **One pass:** we look at each number only once, from left to right. It helps because the work grows in a straight line with the input size, not as a square.
- **Early exit:** the moment we find a repeat, we return. It helps because the answer is already known, so there's no reason to keep looking. Analogy: once you find your lost keys, you stop searching the rest of the house.
- **Trading space for time:** we use extra memory (the set) to avoid the slow double loop. This trade appears in a huge number of problems.

## 6. Code
```cpp
class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> seen;            // numbers we have already met
        for (int x : nums) {
            if (seen.contains(x)) {         // met this number before
                return true;
            }
            seen.insert(x);                 // remember it for later
        }
        return false;                       // every number was unique
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: LeetCode wraps every answer inside a class called `Solution`.
- `public:`: makes the function below usable from outside the class, so LeetCode can call it.
- `bool containsDuplicate(vector<int>& nums) {`: the function returns `bool` (true or false). It takes the list by reference (`&`), which means no copy is made, saving time and memory.
- `unordered_set<int> seen;`: creates an empty set that will hold every number we've already looked at.
- `for (int x : nums) {`: a range-based loop. It hands us each number of `nums` one by one, and calls it `x`.
- `if (seen.contains(x)) {`: asks the set whether `x` is already inside. `contains()` is a C++20 function that returns true or false.
- `return true;`: `x` was already seen, so it's a duplicate and we stop right away.
- `}`: closes the `if`.
- `seen.insert(x);`: `x` is new, so we add it to the set for later numbers to check against.
- `}`: closes the `for` loop.
- `return false;`: the loop finished without returning, so no number repeated.
- `}`: closes the function.
- `};`: closes the class. The semicolon is required after a class in C++.

## 8. Dry run (`nums = [1, 2, 3, 1]`)
| Step | x | Is x in seen? | Action | seen after |
|------|---|---------------|--------|-----------|
| 1 | 1 | No | insert 1 | {1} |
| 2 | 2 | No | insert 2 | {1, 2} |
| 3 | 3 | No | insert 3 | {1, 2, 3} |
| 4 | 1 | **Yes** | return `true` | — |

Answer: `true`.

## 9. Time and space complexity
| Approach | Time | Extra space |
|----------|------|-------------|
| Brute force | O(n²) | O(1) |
| Sorting first, then checking neighbours | O(n log n) | O(1) or O(log n) |
| Hash set (our code) | O(n) average | O(n) |

The set can hold up to `n` numbers in the worst case (when all are unique).

## 10. Tricky parts
- **Check before insert.** If we inserted first and then checked, every number would "find itself" and we'd always return `true`.
- **Negative numbers and zero** work fine. The set doesn't care about the sign.
- **A list of one number** can never have a duplicate, and the code correctly returns `false`.

## 11. Common mistakes
- Starting the brute-force inner loop at `j = 0`, which compares a number with itself and always says `true`.
- Inserting into the set before checking, as explained above.
- Forgetting the final `return false;`, which gives a compile error ("not all paths return a value").
- Using `set` instead of `unordered_set`. It still works, but each lookup is O(log n) instead of O(1).
- Using `seen.count(x)` is also fine; `contains()` just needs C++20, so pick C++20 on LeetCode.

## 12. Pattern
**Hash set "have I seen this?"** Whenever a problem asks about repeats, uniqueness or "first time something appears", think: keep a set of what you've met, and check each new item against it.

Related problems: 1. Two Sum (hash map version of the same idea), 219. Contains Duplicate II, 128. Longest Consecutive Sequence, 202. Happy Number, 141. Linked List Cycle (set version).

## 13. Memory trick
**"Gate register: check the book, then write the name."**

Picture the college gate guard with a thick register. Every student who walks in, the guard first runs a finger down the list ("are you already in here?"). If yes, alarm bell: duplicate! If not, the guard writes the name in. Check first, write second, never the other way round.

## 14. Interview takeaway
How to talk through it out loud:
- **Restate and confirm:** "I need to return true if any value appears at least twice. Can the list be empty or have negatives?" (Both are fine for this approach.)
- **Give the brute force:** "I can compare every pair with two loops. That's O(n²) time and O(1) space."
- **Spot the waste:** "For each number I'm really asking one question: have I seen it before? Re-scanning the whole list to answer that is wasteful."
- **Give the improvement:** "A hash set answers that in O(1). One pass, check then insert. That's O(n) time and O(n) space."
- **Mention the alternative:** "If memory is tight, I can sort first and compare neighbours: O(n log n) time, little extra space, but it changes the original order."
- **Edge cases:** one element, all equal, all different, negative numbers.
- **What interviewers look for:** that you can state the time/space trade-off clearly and pick an approach for a reason. Mentioning the sorting option shows you see more than one road.
