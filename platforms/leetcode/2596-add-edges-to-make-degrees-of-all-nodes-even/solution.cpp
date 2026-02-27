class Solution {
public:
    bool isPossible(int n, vector<vector<int>>& edges) {
        // adjacency sets
        vector<unordered_set<int>> adj(n);
        for (auto &e : edges) {
            int u = e[0] - 1;
            int v = e[1] - 1;
            adj[u].insert(v);
            adj[v].insert(u);
        }
        
        // find odd-degree nodes
        vector<int> odd;
        for (int i = 0; i < n; i++) {
            if (adj[i].size() % 2 == 1) {
                odd.push_back(i);
            }
        }
        
        int m = odd.size();
        if (m == 0) {
            // all even already
            return true;
        }
        
        if (m == 2) {
            int a = odd[0], b = odd[1];
            // try direct edge
            if (!adj[a].count(b)) {
                return true;
            }
            // else try using a third node
            for (int i = 0; i < n; i++) {
                if (i == a || i == b) continue;
                if (!adj[i].count(a) && !adj[i].count(b)) {
                    return true;
                }
            }
            return false;
        }
        
        if (m == 4) {
            int a = odd[0], b = odd[1], c = odd[2], d = odd[3];
            // check the three pairings
            if (!adj[a].count(b) && !adj[c].count(d)) return true;
            if (!adj[a].count(c) && !adj[b].count(d)) return true;
            if (!adj[a].count(d) && !adj[b].count(c)) return true;
            return false;
        }
        
        return false; // impossible otherwise
    }
};
