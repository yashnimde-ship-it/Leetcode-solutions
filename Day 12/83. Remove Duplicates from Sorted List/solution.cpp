class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode* cur = head;                         // walks the list once
        while (cur && cur->next) {
            if (cur->next->val == cur->val)
                cur->next = cur->next->next;          // same value: skip over the copy
            else
                cur = cur->next;                      // different value: move on
        }
        return head;                                  // the first node never changes
    }
};
