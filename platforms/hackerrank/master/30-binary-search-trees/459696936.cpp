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
    Node* insert(Node* root, int data) {
        if (root == nullptr) return new Node(data);
        if (data <= root->data) root->left = insert(root->left, data);
        else root->right = insert(root->right, data);
        return root;
    }

    int getHeight(Node* root) {
        if (root == nullptr) return -1; // edges-based height
        return 1 + max(getHeight(root->left), getHeight(root->right));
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

    cout << myTree.getHeight(root) << "\n";
    return 0;
}
