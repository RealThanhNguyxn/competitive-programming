class Solution {
public:
    int minScore(int n, vector<vector<int>>& roads) {
        // Build adjacency list
        vector<vector<pair<int,int>>> adj(n);
        for (auto &r : roads) {
            int u = r[0] - 1;
            int v = r[1] - 1;
            int d = r[2];
            adj[u].push_back({v, d});
            adj[v].push_back({u, d});
        }
        
        // BFS or DFS from city 1 (index 0)
        vector<bool> visited(n, false);
        queue<int> q;
        q.push(0);
        visited[0] = true;
        
        int ans = INT_MAX;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto &p : adj[u]) {
                int v = p.first;
                int dist = p.second;
                // update min edge weight
                ans = min(ans, dist);
                // continue traversal
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        
        return ans;
    }
};
