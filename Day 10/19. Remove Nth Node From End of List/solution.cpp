class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(0, head);               // fake node before head, so removing head is not special
        ListNode* fast = head;
        ListNode* slow = &dummy;
        while (n--) fast = fast->next;         // give fast a head start of n nodes
        while (fast) {                         // move both until fast falls off the end
            fast = fast->next;
            slow = slow->next;
        }
        ListNode* target = slow->next;         // slow now sits just before the node to remove
        slow->next = target->next;             // unlink it
        delete target;                         // free its memory
        return dummy.next;                     // the (possibly new) head
    }
};
