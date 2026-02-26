class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (head == nullptr) return nullptr;

        // Bước 1: clone tất cả các node (chỉ tạo node mới, chưa liên kết next/random)
        unordered_map<Node*, Node*> mp;
        Node* curr = head;
        while (curr != nullptr) {
            mp[curr] = new Node(curr->val);
            curr = curr->next;
        }

        // Bước 2: gán next và random cho các node mới
        curr = head;
        while (curr != nullptr) {
            mp[curr]->next = mp[curr->next];
            mp[curr]->random = mp[curr->random];
            curr = curr->next;
        }

        // Trả về head của danh sách mới
        return mp[head];
    }
};
