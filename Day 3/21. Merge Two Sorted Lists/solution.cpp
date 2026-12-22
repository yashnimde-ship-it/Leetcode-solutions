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
