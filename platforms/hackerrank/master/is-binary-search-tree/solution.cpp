

/* Hidden stub code will pass a root argument to the function below. Complete the function to solve the challenge. Hint: you may want to write one or more helper functions.  

The Node struct is defined as follows:
	struct Node {
		int data;
		Node* left;
		Node* right;
	}
*/
	bool checkBST(Node* root) {
    vector<Node*> stack;
    Node* cur = root;
    long long prev = 0;
    bool first = true;
    while (cur != NULL || !stack.empty()) {
        while (cur != NULL) {
            stack.push_back(cur);
            cur = cur->left;
        }
        cur = stack.back();
        stack.pop_back();
        if (!first && cur->data <= prev) {
            return false;
        }
        prev = cur->data;
        first = false;
        cur = cur->right;
    }
    return true;
		
	}

