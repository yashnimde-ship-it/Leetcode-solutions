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
    ListNode* middleNode(ListNode* head) {
        ListNode* slow = head;                 // moves 1 step at a time
        ListNode* fast = head;                 // moves 2 steps at a time
        while (fast && fast->next) {           // fast can still take two steps
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;                           // fast hit the end, slow is halfway
    }
};
