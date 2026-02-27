class Solution {
public:
    vector<int> findSmallestSetOfVertices(int n, vector<vector<int>>& edges) {
        vector<int> inDegree(n, 0);
        
        // Count incoming edges
        for (auto &e : edges) {
            inDegree[e[1]]++;
        }
        
        // All nodes with in-degree 0 must be included
        vector<int> result;
        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                result.push_back(i);
            }
        }
        
        return result;
    }
};
