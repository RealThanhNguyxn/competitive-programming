class Solution {
public:
bool fun(TreeNode* root, int lim,int tot){
    if(!root->left && !root->right){if(tot<lim){return false;}return true;}
    bool a,b;
    if(root->left){
        a=fun(root->left,lim,tot+root->left->val);
    }
    if(root->right){
        b=fun(root->right,lim,tot+root->right->val);
    }
    if(a==false){root->left=NULL;}
    if(b==false){root->right=NULL;}
    return (a|b);
}
    TreeNode* sufficientSubset(TreeNode* root, int limit) {
        bool b =fun(root,limit,root->val);
        if(b){return root;}return NULL;
    }
};
