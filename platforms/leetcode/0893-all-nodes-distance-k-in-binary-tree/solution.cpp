class Solution {
private:
    int howfar(TreeNode* root, TreeNode* target, int k, vector<int> & res){
        if(!root) return -1;
        if(root==target){
            neighbour(root, k, res);
            return 1;
        }
        if(root->left){
            int distance = howfar(root->left, target, k, res);
            if (distance!=-1){
                if(k==distance){
                    res.push_back(root->val);
                    return 1+distance;
                }
                else if(distance<k) {
                neighbour(root->right, k-distance-1, res);
                    return 1+distance;
                }
                else return 1+distance;
            }
        }
        if(root->right){
            int distance = howfar(root->right, target,k, res);
            if (distance!=-1){
                if(k==distance){
                    res.push_back(root->val);
                    return 1+distance;
                }
                else if(distance<k) {
                    neighbour(root->left, k-distance-1, res);
                    return 1+distance;
                }
                else return 1+distance;
            }
        }
        return -1;
    }
    void neighbour(TreeNode* root, int k/*how faraway it is*/, vector<int>& res){
        if(!root) return;
        if(k==0){
            res.push_back(root->val);
            return;
        }
        k--;
        if(k<0) return;
       neighbour(root->left, k, res);
       neighbour(root->right, k, res);
    }
public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        vector<int> res;
        howfar(root, target, k, res);
        return res;
    }
};
