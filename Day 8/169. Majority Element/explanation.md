# 169. Majority Element (Easy)

## 1. Problem in simple words
You get a list of numbers. One number appears **more than half** of the time (more than `n / 2` times). Find that number. The problem promises it always exists. The list has 1 to 50,000 numbers, and they can be big or negative.

## 2. Example
- `nums = [3, 2, 3]` → `3` (3 appears 2 times out of 3)
- `nums = [2, 2, 1, 1, 1, 2, 2]` → `2` (2 appears 4 times out of 7)

## 3. Brute force
For every number, count how many times it appears in the whole list. The first one whose count is more than `n / 2` is the answer.

Steps:
- Pick `nums[i]`.
- Walk the whole list and count copies of it.
- If the count is more than `n / 2`, return it.

```cpp
int n = nums.size();
for (int i = 0; i < n; i++) {
    int count = 0;
    for (int j = 0; j < n; j++)
        if (nums[j] == nums[i]) count++;
    if (count > n / 2) return nums[i];
}
return -1;
```
- `int n = nums.size();`: how many numbers we have.
- `for (int i = 0; i < n; i++) {`: try each number as the possible answer.
- `int count = 0;`: start counting copies of `nums[i]` from zero.
- `for (int j = 0; j < n; j++)`: look at every number in the list.
- `if (nums[j] == nums[i]) count++;`: one more copy found.
- `if (count > n / 2) return nums[i];`: more than half? That's the majority, stop here.
- `}`: end of the outer loop.
- `return -1;`: never reached, because the problem promises a majority exists. It's only here so the function always returns something.

**Why it's slow:** for each of the `n` numbers we walk all `n` numbers again, so about `n × n` steps. With 50,000 numbers that is 2.5 billion checks, far too slow.

Analogy: to find who won a class election, you pick one student's name, then read every single ballot to count their votes, then pick the next name and read every ballot again. You read the same ballots thousands of times.

A faster but memory-hungry option is a hash map from number to count (O(n) time, O(n) memory). Sorting and returning the middle number is another (O(n log n) time). The best one uses no extra memory at all.

## 4. Optimized logic: Boyer-Moore voting
Think of it as a fight where every different pair of numbers knocks each other out. The majority has more soldiers than everyone else put together, so it is always the one left standing.

We keep only two things:
- `candidate`: the number currently leading.
- `count`: how far ahead it is.

Steps:
- Start with `count = 0`.
- For each number `x`:
  - If `count == 0`, nobody is leading, so `x` becomes the new `candidate`.
  - If `x == candidate`, the leader gains one: `count++`.
  - Otherwise `x` cancels one of the leader's votes: `count--`.
- At the end, `candidate` is the majority.

Why it works: every `count--` removes one majority vote and one other vote together, or two non-majority votes. Since the majority has more than half of all votes, it can never be fully cancelled out.

Why this helps:
- **Runtime:** one pass, O(n). No hashing, no sorting, just a comparison and an add per number. This is the fastest possible, since we must at least look at each number once.
- **Memory:** two `int`s, O(1). A hash map would store up to 50,000 entries on the heap, which costs a lot on LeetCode's memory chart.
- **Why we don't double-check:** in general Boyer-Moore needs a second pass to confirm the candidate really is a majority. Here the problem promises one exists, so we skip that pass and save time.

Analogy: a crowded room where people of different teams pair up and walk out together, one from each team. Whoever is still in the room at the end must be from the biggest team, because it had more people than all others combined.

## 5. Key concepts
- **Majority means more than half:** this is a strong promise. Why it helps: it guarantees that pairing off different values can never wipe out the majority. Analogy: if more than half of a cricket stadium wears blue, then even if every non-blue fan hugs one blue fan and leaves, blue fans are still left.
- **Boyer-Moore voting algorithm:** keep one candidate and a counter; same value adds, different value subtracts, zero means pick a new candidate. Why it helps: O(n) time with O(1) memory. Analogy: a tug of war where the rope marker moves one step per person.
- **Cancelling pairs:** many array tricks work by letting things cancel out, like Day 7's 136. Single Number, where `x ^ x = 0`. Here, one "for" vote and one "against" vote cancel. Analogy: a plus and a minus sign together make nothing.
- **The ternary operator `a ? b : c`:** a short if-else that gives `b` if `a` is true, else `c`. In our code `(x == candidate) ? 1 : -1` means "+1 if same, -1 if different". Analogy: a light switch with two positions.
- **Range-based for (`for (int x : nums)`):** "for every number `x` in `nums`". Simpler than index loops when we don't need the position.
- **Passing by reference (`vector<int>& nums`):** the `&` means we use LeetCode's list directly instead of copying it.

## 6. Code
```cpp
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int candidate = 0, count = 0;   // Boyer-Moore voting: current leader and its lead
        for (int x : nums) {
            if (count == 0) candidate = x;  // no leader left, so x takes over
            count += (x == candidate) ? 1 : -1;  // same as leader: +1, different: they cancel
        }
        return candidate;  // the majority always survives the cancelling
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects; our function lives inside it.
- `public:`: makes the function callable from LeetCode's test code.
- `int majorityElement(vector<int>& nums) {`: takes the list by reference (`&`, so no copy) and returns the majority number.
- `int candidate = 0, count = 0;   // Boyer-Moore voting: current leader and its lead`: two counters. `candidate` is who's leading now, `count` is the lead. Starting `count` at 0 means "no leader yet", so the starting value of `candidate` doesn't matter.
- `for (int x : nums) {`: look at each number once, from left to right.
- `if (count == 0) candidate = x;  // no leader left, so x takes over`: if the lead has dropped to zero, the current number becomes the new leader.
- `count += (x == candidate) ? 1 : -1;  // same as leader: +1, different: they cancel`: if `x` matches the leader, add 1, else subtract 1. Right after a takeover, `x == candidate`, so the new leader starts with `count = 1`.
- `}`: end of the loop.
- `return candidate;  // the majority always survives the cancelling`: whoever leads at the end is the majority.
- `}`: end of the function.
- `};`: end of the class (the `;` is required after a class in C++).

## 8. Dry run (`nums = [2, 2, 1, 1, 1, 2, 2]`)
| Step | x | count before | candidate after | count after | What happened |
|---|---|---|---|---|---|
| 1 | 2 | 0 | 2 | 1 | no leader, 2 takes over |
| 2 | 2 | 1 | 2 | 2 | same, lead grows |
| 3 | 1 | 2 | 2 | 1 | different, cancel one |
| 4 | 1 | 1 | 2 | 0 | different, cancel one, lead gone |
| 5 | 1 | 0 | 1 | 1 | no leader, 1 takes over |
| 6 | 2 | 1 | 1 | 0 | different, cancel, lead gone |
| 7 | 2 | 0 | 2 | 1 | no leader, 2 takes over |

Answer: `candidate = 2`. Notice that 1 led for a while, but 2 won in the end, exactly as promised.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (count each) | O(n²) | O(1) | for each number, scan all numbers |
| Sort, take middle | O(n log n) | O(1) to O(log n) | sorting dominates; the middle item must be the majority |
| Hash map of counts | O(n) | O(n) | one pass, but stores every distinct number |
| Boyer-Moore (ours) | O(n) | O(1) | one pass, two variables |

No trade-off here: Boyer-Moore is both the fastest and the smallest. That's why it scores at the top of both LeetCode charts.

## 10. Tricky parts
- **The candidate in the middle of the run can be wrong** (in the dry run, 1 led for a while). Only the final candidate is guaranteed.
- **Order of the two lines matters:** check `count == 0` first, then update `count`. If you subtract before checking, you can make `count` negative.
- **The promise matters:** without "a majority always exists", the final candidate could be a number that is not a majority (try `[1, 2, 3]`). Then you'd need a second pass to count it.
- **Values can be negative or up to a billion**, so tricks like a counting array don't work here.

## 11. Common mistakes
- Letting `count` go below zero by subtracting before checking for zero.
- Returning the most frequent number seen "so far" instead of using the voting rule.
- Using `unordered_map` and thinking it's the best answer: correct, but O(n) memory.
- Using `n / 2` wrong in the brute force: the majority needs `count > n / 2`, not `>=`.

## 12. Pattern
**Voting / cancelling pairs (Boyer-Moore).** It belongs to the bigger family of "keep a tiny summary while you scan" problems, like Day 2's 121. Best Time to Buy and Sell Stock (keep the cheapest price) and Day 7's 136. Single Number (keep the XOR).

Other problems that use it:
- 229. Majority Element II (two candidates, for "more than n/3")
- 1150. Check If a Number Is Majority Element in a Sorted Array
- 2404. Most Frequent Even Element (hash map version)
- 136. Single Number (cancelling with XOR)

## 13. Memory trick
**"Different pairs walk away; the majority stays."**

Picture a school assembly hall. Every time a student from a different house meets a student from the leading house, they shake hands and both leave the hall. Because the biggest house has more students than all the other houses combined, when the hall stops emptying, the students still standing all wear that house's colour.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "One number appears more than n/2 times and it always exists. Return it. Can the values be negative? Do I need to confirm it's really a majority?" (Answers: yes, they can; no, it's guaranteed.)
2. **Brute force first:** "For each number I count its copies: O(n²). Too slow for 50,000."
3. **Spot the waste:** "I keep recounting the same numbers. A hash map fixes the time, O(n), but costs O(n) memory. Sorting puts the majority in the middle, but costs O(n log n)."
4. **The improvement:** "Since the majority is more than half, I can let different values cancel each other. I keep one candidate and a counter. Same value adds one, different subtracts one, zero means a new candidate. One pass, O(n) time, O(1) memory."
5. **Why it's correct:** say the "pairs walk away" argument in one sentence. Interviewers want to hear why it works, not just the code.
6. **Edge cases:** a single number (`[5]` returns 5), all the same, the majority at the end of the list (the dry run shows it still wins).
7. **What interviewers look for:** that you start simple, know the hash-map answer, and then reach O(1) memory with a clear reason. Mentioning that without the guarantee you'd add a second counting pass shows real understanding.
