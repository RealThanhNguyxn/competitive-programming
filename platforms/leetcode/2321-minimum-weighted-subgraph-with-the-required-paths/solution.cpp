class Solution {
public:
    long long minimumWeight(int n, vector<vector<int>>& edges, int src1, int src2, int dest) {
        // Build adjacency lists
        vector<vector<pair<int,int>>> graph(n), reverseGraph(n);
        for (auto &e : edges) {
            int u = e[0], v = e[1], w = e[2];
            graph[u].push_back({v, w});
            reverseGraph[v].push_back({u, w});
        }
        
        // Compute shortest paths from src1, src2 on forward graph
        vector<long long> d1 = dijkstra(graph, src1, n);
        vector<long long> d2 = dijkstra(graph, src2, n);
        
        // Compute shortest paths from dest on reversed graph (gives i -> dest)
        vector<long long> d3 = dijkstra(reverseGraph, dest, n);
        
        const long long INF = LLONG_MAX / 4;
        long long result = INF;
        
        // Check all possible meeting points
        for (int i = 0; i < n; i++) {
            if (d1[i] == INF || d2[i] == INF || d3[i] == INF) continue;
            result = min(result, d1[i] + d2[i] + d3[i]);
        }
        
        return result == INF ? -1 : result;
    }

private:
    static vector<long long> dijkstra(
        const vector<vector<pair<int,int>>> &adj,
        int start, int n
    ) {
        const long long INF = LLONG_MAX / 4;
        vector<long long> dist(n, INF);
        dist[start] = 0;
        priority_queue<pair<long long,int>,
                       vector<pair<long long,int>>,
                       greater<pair<long long,int>>> pq;
        pq.push({0, start});
        
        while (!pq.empty()) {
            auto [curDist, u] = pq.top(); pq.pop();
            if (curDist > dist[u]) continue;
            for (auto &pr : adj[u]) {
                int v = pr.first;
                long long w = pr.second;
                if (curDist + w < dist[v]) {
                    dist[v] = curDist + w;
                    pq.push({dist[v], v});
                }
            }
        }
        
        return dist;
    }
};
