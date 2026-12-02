

/* 
The structure of the node is

typedef struct node {

	int freq;
    char data;
    node * left;
    node * right;
    
} node;

*/


void decode_huff(node * root, string s) {
    if (root == NULL) {
        return;
    }
    if (root->left == NULL && root->right == NULL) {
        for (size_t i = 0; i < s.length(); ++i) {
            cout << root->data;
        }
        return;
    }
    node* cur = root;
    for (size_t i = 0; i < s.length(); ++i) {
        if (s[i] == '0') {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
        if (cur->left == NULL && cur->right == NULL) {
            cout << cur->data;
            cur = root;
        }
    }
    
}

