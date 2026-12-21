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
