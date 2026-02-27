class Solution {
public:
    int countCompleteComponents(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (auto &e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        
        vector<bool> visited(n, false);
        int ans = 0;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                // DFS to explore one connected component
                int nodes = 0; 
                int degreeSum = 0;
                stack<int> st;
                st.push(i);
                visited[i] = true;
                
                while (!st.empty()) {
                    int u = st.top();
                    st.pop();
                    
                    nodes++;
                    degreeSum += adj[u].size();
                    
                    for (int v : adj[u]) {
                        if (!visited[v]) {
                            visited[v] = true;
                            st.push(v);
                        }
                    }
                }
                
                // Check if this component is complete
                if (nodes * (nodes - 1) == degreeSum) {
                    ans++;
                }
            }
        }
        
        return ans;
    }
};
