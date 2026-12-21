# 206. Reverse Linked List (Easy)

## 1. Problem in simple words
You get the first node (`head`) of a singly linked list. Each node holds a number and an arrow (`next`) pointing to the next node. Flip the list so it goes the other way, and return the new first node.

## 2. Example
- `1 → 2 → 3 → 4 → 5` becomes `5 → 4 → 3 → 2 → 1`. Return the node holding 5.
- `1 → 2` becomes `2 → 1`.
- An empty list stays empty: return `nullptr`.

## 3. Brute force
Copy all the values into a vector, then write them back into the nodes in reverse order.

Steps:
- Walk the list and push every value into a vector.
- Walk the list again, and fill each node with values from the end of the vector.
- Return `head`.

```cpp
vector<int> vals;
for (ListNode* p = head; p; p = p->next) vals.push_back(p->val);
int k = (int)vals.size() - 1;
for (ListNode* p = head; p; p = p->next) p->val = vals[k--];
return head;
```
- `vector<int> vals;`: a list to store all the numbers.
- `for (ListNode* p = head; p; p = p->next) vals.push_back(p->val);`: walk node by node until `p` becomes `nullptr`, saving each value.
- `int k = (int)vals.size() - 1;`: start from the last saved value.
- `for (ListNode* p = head; p; p = p->next) p->val = vals[k--];`: walk again, writing values from the back of the vector, then moving `k` one step left.
- `return head;`: same first node, now holding the values in reverse.

**Why it's not the best:** time is O(n), but it uses O(n) extra memory for the vector and walks the list twice. It also changes the values instead of the links, which interviewers usually don't accept as "reversing a list".

Analogy: to reverse the order of coaches in a train, you unload every passenger onto the platform and reload them in reverse order. It works, but it's a lot of extra space and effort when you could just re-hook the coaches.

## 4. Optimized logic
**Flip the arrows one node at a time, using three pointers: `prev`, `curr`, `next`.**

Steps:
- `prev = nullptr` (the reversed part is empty), `curr = head`.
- While `curr` is not `nullptr`:
  - Save `next = curr->next` so we don't lose the rest of the list.
  - Point `curr->next` back to `prev` (flip the arrow).
  - Move `prev` to `curr`, and `curr` to `next`.
- When `curr` is `nullptr`, `prev` is the new head.

Why this helps:
- **Memory:** no vector, just three pointers. O(1) extra space.
- **Runtime:** one pass, and we only change pointers.

Analogy: people standing in a line, each with a hand on the shoulder of the person in front. You go down the line and ask each person to turn around and put their hand on the person who was behind them. Before they turn, you note who was in front, so you know where to go next.

## 5. Key concepts
- **Linked list node:** a small box with a value and a pointer to the next box. The last node points to `nullptr` (nothing). Analogy: a treasure hunt where each clue tells you where the next clue is.
- **Pointer (`ListNode*`):** a variable that stores the address of a node. `curr->next` means "the `next` field of the node `curr` points to". Analogy: a house address written on a card.
- **Saving `next` before you overwrite it:** once you change `curr->next`, the old link is gone. Saving it first is the whole trick. Analogy: taking a photo of the signboard before you repaint it.
- **In-place:** we reuse the existing nodes and only rewire them. O(1) extra memory.
- **`nullptr`:** C++'s "points to nothing". The loop `while (curr)` stops when `curr` becomes `nullptr`.

## 6. Code
```cpp
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;  // the already-reversed part starts empty
        ListNode* curr = head;     // node we are about to flip
        while (curr) {
            ListNode* next = curr->next;  // remember the rest of the list
            curr->next = prev;            // flip this node's arrow backwards
            prev = curr;                  // reversed part now starts at curr
            curr = next;                  // move on to the rest
        }
        return prev;  // prev is the new head
    }
};
```

## 7. Code explanation, line by line
- `/** ... */`: LeetCode's comment showing how `ListNode` is defined. LeetCode already defines it for us, so it stays a comment.
- `class Solution {`: the class LeetCode expects.
- `public:`: makes the function callable by LeetCode.
- `ListNode* reverseList(ListNode* head) {`: takes a pointer to the first node and returns a pointer to the new first node.
- `ListNode* prev = nullptr;`: the reversed part is empty at the start, so it points to nothing. This also becomes the `next` of the old first node, which will be the new last node.
- `ListNode* curr = head;`: start flipping from the first node.
- `while (curr) {`: keep going while there is a node to flip (`curr` is not `nullptr`).
- `ListNode* next = curr->next;`: save where the rest of the list is, before we break that link.
- `curr->next = prev;`: flip the arrow: this node now points back to the reversed part.
- `prev = curr;`: the reversed part now begins at this node.
- `curr = next;`: move to the next node we saved earlier.
- `}`: end of the loop.
- `return prev;`: when `curr` falls off the end, `prev` is the old last node, which is the new head.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`1 → 2 → 3`)
| Step | prev | curr | next saved | Reversed part | Rest |
|---|---|---|---|---|---|
| start | null | 1 | | (empty) | 1 → 2 → 3 |
| 1 | 1 | 2 | 2 | 1 → null | 2 → 3 |
| 2 | 2 | 3 | 3 | 2 → 1 → null | 3 |
| 3 | 3 | null | null | 3 → 2 → 1 → null | (empty) |

`curr` is null, so return `prev` = node 3. The list is `3 → 2 → 1`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force (copy values) | O(n) | O(n) | a vector of all values, two passes |
| Recursive reverse | O(n) | O(n) | each call waits on the call stack (up to 5,000 deep here) |
| Iterative (ours) | O(n) | O(1) | three pointers, one pass |

The iterative version is the best on both time and memory. Recursion is elegant but uses stack memory for every node.

## 10. Tricky parts
- **Empty list:** `head` is `nullptr`. The loop never runs and we return `nullptr`. Correct.
- **One node:** its `next` becomes `nullptr` (already was), and we return it.
- **Order of the four lines:** save `next` first, then flip, then move `prev`, then move `curr`. Any other order loses part of the list.

## 11. Common mistakes
- Flipping `curr->next` before saving it, which cuts off the rest of the list forever.
- Returning `head` instead of `prev`. The old head is now the last node.
- Starting `prev` at `head` instead of `nullptr`, which makes a loop between the first two nodes.
- Swapping values instead of links (an interviewer will ask you to redo it).

## 12. Pattern
**Linked list pointer rewiring (prev / curr / next).** Also used in:
- 92. Reverse Linked List II
- 234. Palindrome Linked List
- 25. Reverse Nodes in k-Group
- 143. Reorder List
- 24. Swap Nodes in Pairs

## 13. Memory trick
**"Save, flip, step, step."**
Picture walking along a row of signposts that all point right. At each signpost you first take a photo of where it points (save), then turn it to point left (flip), then step your left foot onto it (prev = curr) and your right foot onto the next one from the photo (curr = next).

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "I need to reverse the links, not just the values, and return the new head. Empty list returns null."
2. **Brute force:** "I could copy values into an array and write them back reversed. That's O(n) time but O(n) space, and it doesn't really reverse the links."
3. **Spot the waste:** "I don't need any storage: each node only needs its `next` pointed backwards."
4. **The improvement:** "Three pointers. Save next, flip curr->next to prev, then advance prev and curr. O(n) time, O(1) space."
5. **Edge cases:** "Empty list, one node, two nodes."
6. **What interviewers look for:** the correct order of the four lines, no lost nodes, and knowing the recursive version too (and that it costs O(n) stack). Drawing the boxes and arrows on the whiteboard while you talk makes a strong impression.
