class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int nodeCount = parent.size();

        vector<int> firstChild(nodeCount, -1);
        vector<int> nextSibling(nodeCount, -1);

        for (int node = 1; node < nodeCount; ++node) {
            int parentNode = parent[node];
            nextSibling[node] = firstChild[parentNode];
            firstChild[parentNode] = node;
        }

        vector<int> newParent(nodeCount, -1);
        vector<int> preorder;
        preorder.reserve(nodeCount);

        vector<int> lastSeen(26, -1);

        // A negative stack value is the exit marker ~node for that node.
        vector<int> stack;
        stack.reserve(nodeCount);
        stack.push_back(0);

        while (!stack.empty()) {
            int encoded = stack.back();
            stack.pop_back();

            if (encoded < 0) {
                int node = ~encoded;
                int character = s[node] - 'a';
                int restoredParent = newParent[node];

                if (restoredParent == -1 || s[restoredParent] != s[node]) {
                    lastSeen[character] = -1;
                } else {
                    lastSeen[character] = restoredParent;
                }

                continue;
            }

            int node = encoded;
            int character = s[node] - 'a';

            if (node != 0) {
                if (lastSeen[character] != -1) {
                    newParent[node] = lastSeen[character];
                } else {
                    newParent[node] = parent[node];
                }
            }

            preorder.push_back(node);

            stack.push_back(~node);
            lastSeen[character] = node;

            for (int child = firstChild[node]; child != -1; child = nextSibling[child]) {
                stack.push_back(child);
            }
        }

        vector<int> answer(nodeCount, 1);

        for (int index = nodeCount - 1; index > 0; --index) {
            int node = preorder[index];
            answer[newParent[node]] += answer[node];
        }

        return answer;
    }
};

