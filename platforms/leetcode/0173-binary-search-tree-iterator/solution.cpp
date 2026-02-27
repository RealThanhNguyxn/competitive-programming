class BSTIterator {
    vector<int> in;
    int curr;

public:
    BSTIterator(TreeNode* root) {
        curr = 0;
        inorder(root, in);
    }
    
    void inorder(TreeNode * root, vector<int> & in){
        if(!root) return;
        inorder(root->left, in);
        in.push_back(root->val);
        inorder(root->right, in);
    }

    int next() {
        if(curr < in.size()) return in[curr++];
        return -1;
    }
    
    bool hasNext() {
        return curr < in.size();
    }
};
