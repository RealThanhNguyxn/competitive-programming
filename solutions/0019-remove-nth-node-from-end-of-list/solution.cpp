class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(0);
        dummy.next = head;
        ListNode* slow = &dummy;
        ListNode* fast = &dummy;

        for(int i=0;i<n;i++){
            fast=fast->next;
        }
        while(fast->next!=NULL){
            fast=fast->next;
            slow=slow->next;
        }
            // delete Node
            ListNode* deletedNode = slow->next;
            slow->next = slow->next->next;
            deletedNode->next = NULL;

        return dummy.next;
    }
};
