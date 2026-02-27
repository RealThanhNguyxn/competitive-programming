class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // adjacency list: graph[u] = list of (v, w)
        vector<vector<pair<int,int>>> graph(n + 1);
        for (auto &edge : times) {
            int u = edge[0], v = edge[1], w = edge[2];
            graph[u].push_back({v, w});
        }
        
        const int INF = 1e9;
        vector<int> dist(n + 1, INF);
        dist[k] = 0;
        
        // min heap of (distance, node)
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
        pq.push({0, k});
        
        while (!pq.empty()) {
            auto [cd, u] = pq.top();
            pq.pop();
            
            // If we have a larger distance in pq than recorded, skip
            if (cd > dist[u]) continue;
            
            for (auto &p : graph[u]) {
                int v = p.first;
                int w = p.second;
                
                if (cd + w < dist[v]) {
                    dist[v] = cd + w;
                    pq.push({dist[v], v});
                }
            }
        }
        
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INF) return -1;
            ans = max(ans, dist[i]);
        }
        return ans;
    }
};
