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
    ListNode* mergeKLists(vector<ListNode*>& lists) {

        // Custom comparator for min heap (smallest val has highest priority)
        auto cmp = [](ListNode* a, ListNode* b) {
            return a->val > b->val;
        };

        priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> minHeap(cmp);

        // Push all non-null list heads into the heap
        for (ListNode* head : lists) {
            if (head != nullptr) {
                minHeap.push(head);
            }
        }

        // Dummy node to simplify result construction
        ListNode dummy(0);
        ListNode* tail = &dummy;

        // While heap not empty, take smallest node
        while (!minHeap.empty()) {
            ListNode* node = minHeap.top();
            minHeap.pop();

            // Append to merged list
            tail->next = node;
            tail = tail->next;

            // If next exists, push it into heap
            if (node->next != nullptr) {
                minHeap.push(node->next);
            }
        }

        return dummy.next;
    }
};
