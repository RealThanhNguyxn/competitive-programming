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
    vector<int> nextLargerNodes(ListNode* head) {
        vector<int> values;
        
        // Extract all node values into a vector
        ListNode* current = head;
        while (current != nullptr) {
            values.push_back(current->val);
            current = current->next;
        }

        int n = values.size();
        vector<int> answer(n, 0);

        // Stack will store indices of nodes without a found next greater
        stack<int> st;  // stores indices

        for (int i = 0; i < n; ++i) {
            // While stack not empty and current value is greater than
            // value at the index on top of stack:
            // we found the next greater element for index st.top()
            while (!st.empty() && values[i] > values[st.top()]) {
                answer[st.top()] = values[i];
                st.pop();
            }
            // Push this index onto the stack
            st.push(i);
        }

        // Any index still on stack has no next greater value → stays 0

        return answer;
    }
};
