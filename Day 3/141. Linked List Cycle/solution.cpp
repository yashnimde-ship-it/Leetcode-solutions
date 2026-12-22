class Solution {
public:
    bool hasCycle(ListNode *head) {
        ListNode* slow = head;           // moves 1 step at a time
        ListNode* fast = head;           // moves 2 steps at a time
        while (fast && fast->next) {     // fast reached the end means no cycle
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) return true;   // they met inside a loop
        }
        return false;
    }
};
