class Solution {
public:
    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        int m = edges.size();
        // Add original index
        vector<vector<int>> E;
        E.reserve(m);
        for (int i = 0; i < m; i++) {
            E.push_back({edges[i][0], edges[i][1], edges[i][2], i});
        }
        
        // Sort edges by weight
        sort(E.begin(), E.end(), [](auto &a, auto &b){
            return a[2] < b[2];
        });
        
        // Base MST cost
        int baseCost = kruskal(n, E, -1, -1);

        vector<int> critical, pseudo;
        
        for (int i = 0; i < m; i++) {
            // Test critical: skip edge i
            int costSkip = kruskal(n, E, i, -1);
            if (costSkip == -1 || costSkip > baseCost) {
                critical.push_back(E[i][3]);
            } else {
                // Test pseudo: force include edge
                int costUse = kruskal(n, E, -1, i);
                if (costUse == baseCost) {
                    pseudo.push_back(E[i][3]);
                }
            }
        }
        
        // sort final output indices
        sort(critical.begin(), critical.end());
        sort(pseudo.begin(), pseudo.end());
        
        return {critical, pseudo};
    }

private:
    struct DSU {
        vector<int> p, r;
        DSU(int n) : p(n), r(n, 0) {
            iota(p.begin(), p.end(), 0);
        }
        int findp(int x) {
            return p[x] == x ? x : p[x] = findp(p[x]);
        }
        bool unite(int x, int y) {
            x = findp(x), y = findp(y);
            if (x == y) return false;
            if (r[x] < r[y]) swap(x, y);
            p[y] = x;
            if (r[x] == r[y]) r[x]++;
            return true;
        }
    };
    
    // Kruskal with optionally skip an edge 'skipIdx'
    // or force include an edge 'useIdx'
    int kruskal(int n, vector<vector<int>>& E, int skipIdx, int useIdx) {
        DSU dsu(n);
        int cost = 0;
        int cnt = 0;
        
        // If forcing edge useIdx first
        if (useIdx != -1) {
            auto &e = E[useIdx];
            dsu.unite(e[0], e[1]);
            cost += e[2];
            cnt++;
        }
        
        for (int i = 0; i < E.size(); i++) {
            if (i == skipIdx) continue;
            if (useIdx != -1 && i == useIdx) continue;
            
            auto &e = E[i];
            if (dsu.unite(e[0], e[1])) {
                cost += e[2];
                cnt++;
                if (cnt == n - 1) break;
            }
        }
        
        // If not all nodes connected
        if (cnt < n - 1) return -1;
        return cost;
    }
};
