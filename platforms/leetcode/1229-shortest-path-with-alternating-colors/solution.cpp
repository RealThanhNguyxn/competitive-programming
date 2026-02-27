class Solution {
public:
    vector<int> shortestAlternatingPaths(int n, 
        vector<vector<int>>& redEdges, 
        vector<vector<int>>& blueEdges) {
        
        // Build adjacency lists: graph[color][u] = list of neighbors
        vector<vector<int>> graph[2];
        graph[0].assign(n, {}); // red edges
        graph[1].assign(n, {}); // blue edges
        
        for (auto &e : redEdges) {
            graph[0][e[0]].push_back(e[1]);
        }
        for (auto &e : blueEdges) {
            graph[1][e[0]].push_back(e[1]);
        }
        
        const int INF = 1e9;
        vector<vector<int>> dist(n, vector<int>(2, INF));
        
        // Start from 0 with both "previous colors" (as if we can use either next)
        dist[0][0] = 0;
        dist[0][1] = 0;
        
        queue<pair<int,int>> q;
        q.push({0, 0}); // last edge was blue (so we can use red next)
        q.push({0, 1}); // last edge was red (so we can use blue next)
        
        while (!q.empty()) {
            auto [u, prevColor] = q.front();
            q.pop();
            int step = dist[u][prevColor];
            
            // Next color to use is (prevColor ^ 1)
            int nextColor = prevColor ^ 1;
            for (int v : graph[nextColor][u]) {
                if (dist[v][nextColor] == INF) {
                    dist[v][nextColor] = step + 1;
                    q.push({v, nextColor});
                }
            }
        }
        
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            int best = min(dist[i][0], dist[i][1]);
            ans[i] = (best == INF ? -1 : best);
        }
        return ans;
    }
};
