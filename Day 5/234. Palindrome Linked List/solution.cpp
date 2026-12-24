class Solution {
public:
    bool isPalindrome(ListNode* head) {
        ListNode *slow = head, *fast = head;
        while (fast && fast->next) {         // fast moves 2, slow moves 1: slow stops at the middle
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* prev = nullptr;            // reverse the second half, starting at slow
        while (slow) {
            ListNode* nxt = slow->next;
            slow->next = prev;
            prev = slow;
            slow = nxt;
        }
        for (ListNode *a = head, *b = prev; b; a = a->next, b = b->next) {
            if (a->val != b->val) return false;  // compare first half with reversed second half
        }
        return true;
    }
};
