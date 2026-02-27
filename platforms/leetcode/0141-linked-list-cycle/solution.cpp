/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode(int x) : val(x), next(nullptr) {}
 * };
 */
class Solution {
public:
    bool hasCycle(ListNode* head) {
        // Fast and slow pointers
        ListNode* slow = head;
        ListNode* fast = head;

        // Traverse while fast and next of fast exist
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;           // Move slow by 1
            fast = fast->next->next;     // Move fast by 2
            if (slow == fast) {          // They met — cycle exists
                return true;
            }
        }
        return false;  // Fast reached end — no cycle
    }
};
