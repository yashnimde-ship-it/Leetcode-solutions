# 21. Merge Two Sorted Lists (Easy)

## 1. Problem in simple words
You get two linked lists, and each one is already sorted from small to big. Join them into **one** sorted linked list and return its first node. You shouldn't create new nodes: just re-link the nodes you were given, like re-threading beads onto one string.

## 2. Example
- `list1 = [1, 2, 4]`, `list2 = [1, 3, 4]` → `[1, 1, 2, 3, 4, 4]`.
- `list1 = []`, `list2 = []` → `[]`.
- `list1 = []`, `list2 = [0]` → `[0]`.

## 3. Brute force
Copy every value from both lists into an array, sort the array, and build a brand-new list from it.

Steps:
- Walk through `list1` and `list2`, pushing every value into a vector.
- Sort the vector.
- Create a new node for each value and link them.

```cpp
vector<int> vals;
for (ListNode* p = list1; p; p = p->next) vals.push_back(p->val);
for (ListNode* p = list2; p; p = p->next) vals.push_back(p->val);
sort(vals.begin(), vals.end());
ListNode dummy; ListNode* tail = &dummy;
for (int v : vals) { tail->next = new ListNode(v); tail = tail->next; }
return dummy.next;
```
- `vector<int> vals;`: an empty array to hold all the values.
- `for (ListNode* p = list1; p; p = p->next) vals.push_back(p->val);`: walk node by node through `list1` (stop when `p` becomes null) and copy each value.
- The second `for` does the same for `list2`.
- `sort(vals.begin(), vals.end());`: put all values in order.
- `ListNode dummy; ListNode* tail = &dummy;`: a fake starting node and a pointer to the end of the new list.
- `for (int v : vals) { tail->next = new ListNode(v); tail = tail->next; }`: make a new node for each value and hang it at the end.
- `return dummy.next;`: the real first node.

**Why it's wasteful:** sorting costs O((n + m) log(n + m)) even though both lists were already sorted, and it uses O(n + m) extra memory for the array plus a whole new set of nodes. It also breaks the rule of re-using the original nodes.

Analogy: two teachers each hand you a line of students already sorted by height. Instead of just merging the two lines, you send everyone to the playground, measure them all again, and form a new line from scratch.

## 4. Optimized logic
**Merge like a zipper: always take the smaller of the two front nodes.**

Steps:
- Make a `dummy` node to stand before the answer, and a `tail` pointer that marks the end of the merged list so far.
- While both lists still have nodes:
  - Compare the two heads. Hook the smaller one onto `tail`, and move that list's head forward by one.
  - Move `tail` forward to the node we just added.
- When one list runs out, the other one is already sorted and every node in it is at least as big as what we've merged. Hook the whole rest onto `tail` in one step.
- Return `dummy.next`.

Why this helps:
- **Runtime:** each node is looked at once: O(n + m). No sorting, because both lists are already sorted.
- **Memory:** O(1) extra. We only change `next` pointers; no new nodes, no array.
- **Dummy on the stack:** `ListNode dummy;` is a local variable, not `new ListNode()`, so there's no heap allocation and nothing to delete later.
- **Attach the leftover in one line:** instead of looping over the remaining nodes one by one, we link the whole remaining chain at once.
- **Loop, not recursion:** a recursive merge is shorter to write but uses one stack frame per node. The loop keeps memory at O(1), which helps on LeetCode's memory chart.

Analogy: a zipper. The two rows of teeth are already in order; the slider just picks the next tooth from the left or right side, one at a time. When one side ends, the rest of the other side is already lined up.

## 5. Key concepts
- **Linked list node (`ListNode`):** a box holding a value (`val`) and an arrow (`next`) to the next box. The last box's arrow is `nullptr` (points to nothing). Analogy: a train where each coach is hooked to the next.
- **Pointer (`ListNode*`):** a variable that stores where a node lives in memory. `p->val` means "the val of the node p points to". Analogy: a slip of paper with a house address on it.
- **Dummy (sentinel) node:** a fake first node so we never need a special case for "the merged list is still empty". The real answer starts at `dummy.next`. Analogy: a placeholder engine at the front of the train that you unhook at the end.
- **Tail pointer:** always points at the last node of the merged list, so adding a node is one step instead of walking from the start each time. Analogy: keeping your finger on the last coach so you know where to hook the next one.
- **Two-pointer merge:** two "fingers", one in each list, and we always move the finger with the smaller value. Used in merge sort too.
- **Re-linking instead of copying:** changing arrows is O(1) and needs no new memory, compared with making new nodes.

## 6. Code
```cpp
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy;              // fake starting node on the stack, no new memory
        ListNode* tail = &dummy;     // last node of the merged list so far
        while (list1 && list2) {
            if (list1->val <= list2->val) {   // take the smaller head
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;       // move tail forward
        }
        tail->next = list1 ? list1 : list2;   // attach whatever is left in one go
        return dummy.next;           // real head is after the dummy
    }
};
```

## 7. Code explanation, line by line
- `class Solution {`: the class LeetCode expects.
- `public:`: lets LeetCode's tester call our function.
- `ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {`: takes pointers to the first node of each list and returns a pointer to the first node of the merged list. `ListNode*` means "address of a node".
- `ListNode dummy;`: creates one fake node as a normal local variable (on the stack). Its `next` starts as `nullptr`. No `new`, so no heap memory and no leak.
- `ListNode* tail = &dummy;`: `&dummy` means "the address of dummy". `tail` starts there because, at first, the merged list is just the dummy.
- `while (list1 && list2) {`: loop while both lists still have nodes. A pointer used as a condition is `true` when it isn't null.
- `if (list1->val <= list2->val) {`: compare the two front values. `->` reads a field through a pointer. We use `<=` so that on a tie we take from `list1` first (keeps equal values in their original order, which is called "stable").
- `tail->next = list1;`: hook list1's front node onto the end of the merged list.
- `list1 = list1->next;`: move list1's front forward to its next node.
- `} else {`: otherwise list2's front value is smaller.
- `tail->next = list2;`: hook list2's front node onto the end.
- `list2 = list2->next;`: move list2's front forward.
- `}`: end of the if/else.
- `tail = tail->next;`: the node we just hooked on is now the last one, so move `tail` to it.
- `}`: end of the loop.
- `tail->next = list1 ? list1 : list2;`: one list is now empty. `a ? b : c` means "if a, then b, else c". So we attach whichever list still has nodes (or `nullptr` if both are empty). Those leftover nodes are already sorted and linked, so one assignment attaches all of them.
- `return dummy.next;`: the first real node of the merged list comes right after the dummy.
- `}`: end of the function.
- `};`: end of the class.

## 8. Dry run (`list1 = [1, 2, 4]`, `list2 = [1, 3, 4]`)
| Step | list1 front | list2 front | Take | Merged so far |
|---|---|---|---|---|
| 1 | 1 | 1 | list1's 1 (tie goes to list1) | 1 |
| 2 | 2 | 1 | list2's 1 | 1 → 1 |
| 3 | 2 | 3 | list1's 2 | 1 → 1 → 2 |
| 4 | 4 | 3 | list2's 3 | 1 → 1 → 2 → 3 |
| 5 | 4 | 4 | list1's 4 | 1 → 1 → 2 → 3 → 4 |
| end | null | 4 | attach rest of list2 | 1 → 1 → 2 → 3 → 4 → 4 |

Answer: `[1, 1, 2, 3, 4, 4]`.

## 9. Time and space complexity
| Version | Time | Extra space | Why |
|---|---|---|---|
| Brute force | O((n+m) log(n+m)) | O(n+m) | copy, sort, build new nodes |
| Recursive merge | O(n+m) | O(n+m) stack | one call per node |
| Optimized (loop) | O(n+m) | O(1) | each node visited once; only pointers change |

No time-vs-memory trade-off between the brute force and the loop: the loop wins on both. The recursive version is equally fast but uses more memory.

## 10. Tricky parts
- **Empty lists:** if either list is empty from the start, the `while` loop never runs and the last line attaches the other list. Both empty gives `nullptr`. No special case needed, thanks to the dummy.
- **Forgetting to move `tail`:** if you skip `tail = tail->next;`, you keep overwriting the same link and lose nodes.
- **Returning `dummy` instead of `dummy.next`:** the dummy is fake; the answer starts after it.

## 11. Common mistakes
- Writing `ListNode* dummy = new ListNode();` and never deleting it (small memory leak; also slower than a stack variable).
- Looping over the leftover nodes one by one instead of attaching the whole rest at once.
- Moving the wrong list's pointer after linking.
- Creating new nodes with `new ListNode(val)` instead of re-using the existing ones.
- Losing the head because you didn't keep a dummy or a saved head pointer.

## 12. Pattern
**Two-pointer merge with a dummy node.** Also used in:
- 88. Merge Sorted Array
- 23. Merge k Sorted Lists
- 148. Sort List (merge sort on a list)
- 2. Add Two Numbers (dummy + tail building)
- 86. Partition List

## 13. Memory trick
**"Dummy at the front, zip the smaller, glue the rest."**
Picture a zipper with a little metal tab (the dummy) at the top. The slider grabs whichever tooth is lower, left or right, and when one side runs out, you just press the rest of the other side flat, because it's already lined up.

## 14. Interview takeaway
How to talk it through out loud:
1. **Restate and confirm:** "Both lists are sorted non-decreasing. I return one sorted list using the same nodes. Either list may be empty."
2. **Brute force:** "Copy values into an array, sort, rebuild. O((n+m) log(n+m)) time and O(n+m) space, and it ignores that the inputs are sorted."
3. **Spot the waste:** "Since both are sorted, the smallest remaining value is always at one of the two fronts. I never need to sort."
4. **The improvement:** "Walk both lists with two pointers, always link the smaller front to a tail pointer, then attach the leftover. A dummy node avoids special-casing the head. O(n+m) time, O(1) space."
5. **Edge cases:** "One or both lists empty; duplicate values; one list much longer than the other."
6. **What interviewers look for:** clean pointer handling without losing nodes, using a dummy node (shows you know the trick), and knowing the recursive version costs O(n+m) stack. A common follow-up is "merge k sorted lists" (problem 23): use a min-heap or merge pairs, which builds directly on this.
