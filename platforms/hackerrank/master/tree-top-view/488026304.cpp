

/*
class Node {
    public:
        int data;
        Node *left;
        Node *right;
        Node(int d) {
            data = d;
            left = NULL;
            right = NULL;
        }
};

*/

    void topView(Node * root) {
    if (root == NULL) {
        return;
    }
    map<int, int> view;
    queue<pair<Node*, int> > q;
    q.push(make_pair(root, 0));
    while (!q.empty()) {
        pair<Node*, int> cur = q.front();
        q.pop();
        Node* node = cur.first;
        int hd = cur.second;
        if (view.find(hd) == view.end()) {
            view[hd] = node->data;
        }
        if (node->left != NULL) {
            q.push(make_pair(node->left, hd - 1));
        }
        if (node->right != NULL) {
            q.push(make_pair(node->right, hd + 1));
        }
    }
    for (map<int, int>::iterator it = view.begin(); it != view.end(); ++it) {
        cout << it->second << " ";
    }


    }

