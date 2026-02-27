class Solution {
public:
    int maximalPathQuality(vector<int>& values, vector<vector<int>>& edges, int maxTime) {
        int n = values.size();
        vector<vector<pair<int,int>>> graph(n);
        
        // Build adjacency list
        for (auto &e : edges) {
            int u = e[0], v = e[1], t = e[2];
            graph[u].push_back({v, t});
            graph[v].push_back({u, t});
        }
        
        vector<int> seen(n, 0);
        seen[0] = 1;  // start at node 0
        int ans = 0;
        
        // DFS backtracking
        function<void(int,int,int)> dfs = [&](int u, int quality, int time) {
            // If we're at node 0, try to update answer
            if (u == 0) {
                ans = max(ans, quality);
            }
            
            // Explore neighbors
            for (auto &p : graph[u]) {
                int v = p.first, t = p.second;
                if (time + t > maxTime) continue;
                
                int addVal = (seen[v] == 0 ? values[v] : 0);
                ++seen[v];
                dfs(v, quality + addVal, time + t);
                --seen[v];
            }
        };
        
        // initial call: at 0, with quality = values[0], time = 0
        dfs(0, values[0], 0);
        
        return ans;
    }
};
