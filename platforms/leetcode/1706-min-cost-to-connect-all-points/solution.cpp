class Solution {
public:
    vector<int> parent, rankv;

    int findp(int x) {
        if (parent[x] != x)
            parent[x] = findp(parent[x]);
        return parent[x];
    }
    
    bool unite(int x, int y) {
        int px = findp(x), py = findp(y);
        if (px == py) return false;
        if (rankv[px] < rankv[py]) swap(px, py);
        parent[py] = px;
        if (rankv[px] == rankv[py]) rankv[px]++;
        return true;
    }

    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        
        // Build all edges
        vector<array<int,3>> edges;
        edges.reserve(n * (n - 1) / 2);
        
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int dist = abs(points[i][0] - points[j][0]) +
                           abs(points[i][1] - points[j][1]);
                edges.push_back({dist, i, j});
            }
        }
        
        // Sort edges by cost
        sort(edges.begin(), edges.end(),
             [](auto &a, auto &b){ return a[0] < b[0]; });
        
        parent.resize(n);
        rankv.assign(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;
        
        int cost = 0, cnt = 0;
        for (auto &e : edges) {
            if (unite(e[1], e[2])) {
                cost += e[0];
                if (++cnt == n - 1) break;
            }
        }
        
        return cost;
    }
};
