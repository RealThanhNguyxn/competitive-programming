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
    Node* insert(Node* head, int data) {
        Node* node = new Node(data);
        if (head == nullptr) return node;

        Node* cur = head;
        while (cur->next != nullptr) cur = cur->next;
        cur->next = node;
        return head;
    }

    void display(Node* head) {
        Node* start = head;
        while (start) {
            cout << start->data << " ";
            start = start->next;
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Node* head = nullptr;
    Solution mylist;

    int T;
    cin >> T;
    while (T--) {
        int data;
        cin >> data;
        head = mylist.insert(head, data);
    }
    mylist.display(head);
    return 0;
}
