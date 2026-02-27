class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        const int INF = 1e9;
        vector<vector<int>> dist(n, vector<int>(n, INF));

        // Distance to itself is 0
        for (int i = 0; i < n; i++) {
            dist[i][i] = 0;
        }
        
        // Build the graph (bidirectional)
        for (auto &e : edges) {
            int u = e[0], v = e[1], w = e[2];
            dist[u][v] = min(dist[u][v], w);
            dist[v][u] = min(dist[v][u], w);
        }
        
        // Floyd–Warshall: all-pairs shortest paths
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }
        
        int answer = -1;
        int minReachable = n + 1;  // init larger than possible
        
        // Evaluate each city
        for (int i = 0; i < n; i++) {
            int countReachable = 0;
            for (int j = 0; j < n; j++) {
                if (i != j && dist[i][j] <= distanceThreshold) {
                    ++countReachable;
                }
            }
            // If smaller or equal, update (equal => larger index wins)
            if (countReachable <= minReachable) {
                minReachable = countReachable;
                answer = i;
            }
        }
        
        return answer;
    }
};
