class Graph {
private:
    int n;
    vector<vector<pair<int,int>>> adj;

public:
    Graph(int n, vector<vector<int>>& edges) {
        this->n = n;
        adj.resize(n);
        
        for (auto &e : edges) {
            int u = e[0], v = e[1], w = e[2];
            adj[u].push_back({v, w});
        }
    }
    
    void addEdge(vector<int> edge) {
        int u = edge[0], v = edge[1], w = edge[2];
        adj[u].push_back({v, w});
    }
    
    int shortestPath(int node1, int node2) {
        const long long INF = LLONG_MAX / 4;
        vector<long long> dist(n, INF);
        dist[node1] = 0;
        
        priority_queue<
            pair<long long,int>,
            vector<pair<long long,int>>,
            greater<pair<long long,int>>
        > pq;
        
        pq.push({0, node1});
        
        while (!pq.empty()) {
            auto [cd, u] = pq.top();
            pq.pop();
            
            if (cd > dist[u]) continue;
            if (u == node2) return cd;  // early exit
            
            for (auto &p : adj[u]) {
                int v = p.first;
                long long w = p.second;
                
                if (cd + w < dist[v]) {
                    dist[v] = cd + w;
                    pq.push({dist[v], v});
                }
            }
        }
        
        return -1;
    }
};
