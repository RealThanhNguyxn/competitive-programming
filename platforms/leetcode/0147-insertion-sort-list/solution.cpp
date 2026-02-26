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
    ListNode* insertionSortList(ListNode* head) {
        if (!head || !head->next) return head;

        ListNode* dummy = new ListNode(INT_MIN); // head of sorted list
        ListNode* curr = head;
        
        while (curr) {
            ListNode* nextNode = curr->next;
            ListNode* p = dummy;

            // find insertion point
            while (p->next && p->next->val < curr->val) {
                p = p->next;
            }

            // insert curr
            curr->next = p->next;
            p->next = curr;

            curr = nextNode;
        }

        return dummy->next;
    }
};
