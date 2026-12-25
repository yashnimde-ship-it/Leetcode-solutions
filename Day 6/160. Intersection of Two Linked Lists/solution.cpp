class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        ListNode *a = headA, *b = headB;
        while (a != b) {                    // meet at the shared node, or both at nullptr
            a = a ? a->next : headB;        // end of A: jump to the start of B
            b = b ? b->next : headA;        // end of B: jump to the start of A
        }
        return a;
    }
};
