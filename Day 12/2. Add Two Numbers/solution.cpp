class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* head = l1;                          // the answer reuses l1's nodes
        ListNode* prev = nullptr;                     // last node of the answer so far
        int carry = 0;
        while (l1 || l2) {
            if (!l1) {                                // l1 ran out: carry on over l2's nodes
                prev->next = l2;
                l1 = l2;
                l2 = nullptr;
            }
            int sum = l1->val + carry + (l2 ? l2->val : 0);
            l1->val = sum % 10;                       // the digit that stays here
            carry = sum / 10;                         // the 1 (or 0) that moves on
            prev = l1;
            l1 = l1->next;
            if (l2) l2 = l2->next;
        }
        if (carry) prev->next = new ListNode(1);      // e.g. 5 + 5 = 10 needs one extra node
        return head;
    }
};
