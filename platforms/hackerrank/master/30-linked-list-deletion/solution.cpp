#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};

class Solution {
public:
    Node* removeDuplicates(Node* head) {
        Node* cur = head;
        while (cur != nullptr && cur->next != nullptr) {
            if (cur->data == cur->next->data) {
                Node* del = cur->next;
                cur->next = cur->next->next;
                delete del;
            } else {
                cur = cur->next;
            }
        }
        return head;
    }

    Node* insert(Node* head, int data) {
        Node* node = new Node(data);
        if (head == nullptr) return node;
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
        return head;
    }

    void display(Node* head) {
        for (Node* cur = head; cur; cur = cur->next) cout << cur->data << " ";
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    Node* head = nullptr;
    Solution mylist;

    while (T--) {
        int data;
        cin >> data;
        head = mylist.insert(head, data);
    }

    head = mylist.removeDuplicates(head);
    mylist.display(head);

    return 0;
}
