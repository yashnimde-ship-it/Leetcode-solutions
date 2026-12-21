# 121. Best Time to Buy and Sell Stock (Easy)

## 1. Problem in simple words
`prices[i]` is the price of one share on day `i`. You may buy **once** and sell **once**, and you must buy before you sell. What is the most money you can make? If every choice loses money, don't trade at all and return `0`.

## 2. Example
- `prices = [7, 1, 5, 3, 6, 4]` → `5`. Buy on day 1 at price 1, sell on day 4 at price 6: profit 6 − 1 = 5.
- `prices = [7, 6, 4, 3, 1]` → `0`. The price only falls, so the best move is not to trade.

Note: buying at 1 and "selling" at 7 is not allowed, because day 0 (price 7) comes before day 1.

## 3. Brute force
Try every pair of days: a buy day `i` and a later sell day `j`. Keep the best profit.

Steps:
- For each buy day `i`,
- for each sell day `j` after `i`,
- compute `prices[j] - prices[i]` and remember the biggest one.

```cpp
int best = 0;
for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
        best = max(best, prices[j] - prices[i]);
return best;
```
- `int best = 0;`: start at 0, which also covers "don't trade".
- `for (int i = 0; i < n; i++)`: choose the buy day.
- `for (int j = i + 1; j < n; j++)`: choose a sell day strictly after the buy day.
- `best = max(best, prices[j] - prices[i]);`: keep the larger of the old best and this pair's profit.
- `return best;`: the best profit over all pairs.

**Why it's slow:** about `n × n / 2` pairs. LeetCode allows 1,00,000 days, so about 5 billion pairs. Time limit exceeded.

Analogy: to find your best possible deal on a phone over a month, you write down every pair of "buy date, sell date" on paper and compute each profit. Most of that paperwork is pointless.

## 4. Optimized logic
**Walk through the days once and remember the cheapest price so far.** On each day, the best you could do by selling today is `today's price − cheapest earlier price`. Keep the biggest such value.

Steps:
- `minPrice` = a very large number at first, `best` = 0.
- For each price:
  - If it's lower than `minPrice`, it's a better day to buy: update `minPrice`.
  - Otherwise, check if selling today beats `best`: update `best`.
- Return `best`.

Why this helps:
- **Runtime:** one pass, O(n), instead of O(n²). For each sell day, the only buy day that matters is the cheapest one before it, so we don't need to try the others.
- **Memory:** two integers. No extra arrays.
- **Small speed-up:** `else if` — on a day that sets a new minimum, profit for selling that same day is 0, so we skip that check.

Analogy: you're tracking onion prices at the sabzi mandi every day. You keep one note in your pocket: "lowest price I've seen so far". Each day you ask, "if I had bought at that lowest price, how much would I make selling today?" You only ever need that one note.

## 5. Key concepts
- **Running minimum:** a variable that always holds the smallest value seen so far. It helps because the best buy day for any sell day is just the cheapest earlier day. Analogy: remembering the lowest petrol price you've seen this month.
- **One-pass greedy:** we make the best local decision each day (update min, or update best) and it gives the global answer. Analogy: picking the shortest queue as you walk past each counter.
- **Order matters:** because we update `minPrice` only from days we've already passed, we automatically guarantee "buy before sell".
- **`INT_MAX`:** the largest possible `int`. Starting `minPrice` there means the first price always becomes the minimum.
- **Range-based for loop (`for (int price : prices)`):** reads each element directly, without index arithmetic. Simple and fast.

## 6. Code
```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int minPrice = INT_MAX;  // cheapest buy price seen so far
        int best = 0;            // best profit so far (0 = don't trade)
        for (int price : prices) {
            if (price < minPrice) minPrice = price;               // better day to buy
            else if (price - minPrice > best) best = price - minPrice;  // better day to sell
        }
        return best;
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode's tester call the function.
- `int maxProfit(vector<int>& prices) {`: takes the prices and returns the best profit. The `&` means we get a reference to LeetCode's list, not a copy, which saves time and memory.
- `int minPrice = INT_MAX;`: cheapest price so far. Starting at the largest possible int means the first real price will replace it.
- `int best = 0;`: best profit so far. 0 means "no trade", which is always allowed.
- `for (int price : prices) {`: visit each day's price in order.
- `if (price < minPrice) minPrice = price;`: found a cheaper buy price; remember it.
- `else if (price - minPrice > best) best = price - minPrice;`: otherwise, selling today at `price` after buying at `minPrice` might beat our best; if so, save it.
- `}`: end of the loop.
- `return best;`: the best profit we found.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`prices = [7, 1, 5, 3, 6, 4]`)
| Day | price | minPrice after | price − minPrice | best after |
|---|---|---|---|---|
| start | | ∞ | | 0 |
| 0 | 7 | 7 (new min) | | 0 |
| 1 | 1 | 1 (new min) | | 0 |
| 2 | 5 | 1 | 4 | 4 |
| 3 | 3 | 1 | 2 | 4 |
| 4 | 6 | 1 | 5 | 5 |
| 5 | 4 | 1 | 3 | 5 |

Answer: `5`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force | O(n²) | O(1) | every buy/sell pair |
| Optimized | O(n) | O(1) | one pass, two variables |

No time-vs-memory trade-off: the optimized version wins on both.

## 10. Tricky parts
- **Falling prices:** the answer is 0, not a negative number. Starting `best` at 0 handles it.
- **Buy before sell:** you can't use a later low price with an earlier high price. Updating `minPrice` only as we go guarantees the order.
- **Single day:** no sale possible, answer 0. The loop just sets `minPrice` and returns 0.

## 11. Common mistakes
- Returning `max(prices) - min(prices)`. That ignores the order of days.
- Starting `best` at `INT_MIN` or a negative value, which can return a loss.
- Updating `minPrice` after computing profit on the same day in a way that lets you "sell before buying" (here it's safe because both use only past days).
- Using two nested loops and getting Time Limit Exceeded.

## 12. Pattern
**Running min/max in one pass (Kadane-style thinking).** Also used in:
- 53. Maximum Subarray
- 122. Best Time to Buy and Sell Stock II
- 2016. Maximum Difference Between Increasing Elements
- 1014. Best Sightseeing Pair

## 13. Memory trick
**"Remember the cheapest, check today's profit."**
Picture a shopkeeper with a single sticky note on the counter that says "lowest price so far". Every morning he looks at today's price: if it's lower, he rewrites the note; if it's higher, he smiles and checks if today would be his best sale ever.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "One buy, one sell, buy first. If no profit is possible I return 0. Prices are non-negative integers."
2. **Brute force:** "Try every buy day with every later sell day. That's O(n²), too slow for 10^5 days."
3. **Spot the waste:** "For a fixed sell day, I only care about the cheapest earlier day. Re-checking all earlier days is wasted work."
4. **The improvement:** "Keep a running minimum. Each day, profit = price − minimum so far. One pass, O(n) time, O(1) space."
5. **Edge cases:** "Strictly falling prices, one day only, all prices equal."
6. **What interviewers look for:** that you explain why the running minimum is enough (the key insight), that you handle the 'no profit' case, and that you can extend the idea: they often follow up with 'what if you can trade many times?' (Problem 122: add up every rise).
