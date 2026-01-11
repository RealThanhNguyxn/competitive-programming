#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;
    Node(int d) : data(d), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    void levelOrder(Node* root) {
        if (root == nullptr) return;

        queue<Node*> q;
        q.push(root);

        while (!q.empty()) {
            Node* cur = q.front();
            q.pop();

            cout << cur->data << " ";

            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
    }

    Node* insert(Node* root, int data) {
        if (root == nullptr) return new Node(data);
        if (data <= root->data) root->left = insert(root->left, data);
        else root->right = insert(root->right, data);
        return root;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Solution myTree;
    Node* root = nullptr;

    int T;
    cin >> T;
    while (T--) {
        int data;
        cin >> data;
        root = myTree.insert(root, data);
    }

    myTree.levelOrder(root);
    return 0;
}
