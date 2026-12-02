

/* Node is defined as :
typedef struct node
{
    int val;
    struct node* left;
    struct node* right;
    int ht;
} node; */


node * insert(node * root,int val)
{
    function<int(node*)> getHeight = [](node* n) -> int {
        if (n == NULL) {
            return -1;
        }
        return n->ht;
    };
    function<void(node*)> updateHeight = [&](node* n) {
        if (n != NULL) {
            int lh = getHeight(n->left);
            int rh = getHeight(n->right);
            n->ht = (lh > rh ? lh : rh) + 1;
        }
    };
    function<node*(node*)> rotateRight = [&](node* y) -> node* {
        node* x = y->left;
        node* t2 = x->right;
        x->right = y;
        y->left = t2;
        updateHeight(y);
        updateHeight(x);
        return x;
    };
    function<node*(node*)> rotateLeft = [&](node* x) -> node* {
        node* y = x->right;
        node* t2 = y->left;
        y->left = x;
        x->right = t2;
        updateHeight(x);
        updateHeight(y);
        return y;
    };
    if (root == NULL) {
        node* newNode = new node();
        newNode->val = val;
        newNode->left = NULL;
        newNode->right = NULL;
        newNode->ht = 0;
        return newNode;
    }
    if (val < root->val) {
        root->left = insert(root->left, val);
    } else if (val > root->val) {
        root->right = insert(root->right, val);
    } else {
        return root;
    }
    updateHeight(root);
    int bal = getHeight(root->left) - getHeight(root->right);
    if (bal > 1 && val < root->left->val) {
        return rotateRight(root);
    }
    if (bal < -1 && val > root->right->val) {
        return rotateLeft(root);
    }
    if (bal > 1 && val > root->left->val) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if (bal < -1 && val < root->right->val) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
    return root;
}
