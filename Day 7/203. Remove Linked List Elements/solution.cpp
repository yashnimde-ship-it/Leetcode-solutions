class Solution {
public:
    ListNode* removeElements(ListNode* head, int val) {
        ListNode dummy(0, head);                 // fake node before head, so head is not a special case
        ListNode* prev = &dummy;                 // last node we decided to keep
        while (prev->next) {                     // look at the node right after prev
            if (prev->next->val == val)
                prev->next = prev->next->next;   // skip it: unlink the unwanted node
            else
                prev = prev->next;               // keep it and step forward
        }
        return dummy.next;                       // real head (may have changed)
    }
};
