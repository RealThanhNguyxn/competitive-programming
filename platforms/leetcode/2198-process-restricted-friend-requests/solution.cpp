class UnionFind {
public:
    UnionFind(int n) : parent(n), rank(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;

        if (rank[a] < rank[b]) {
            parent[a] = b;
        } else if (rank[a] > rank[b]) {
            parent[b] = a;
        } else {
            parent[a] = b;
            rank[b]++;
        }
    }

private:
    vector<int> parent;
    vector<int> rank;
};

class Solution {
public:
    vector<bool> friendRequests(int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests) {

        UnionFind uf(n);
        vector<bool> result;
        result.reserve(requests.size());

        for (auto &req : requests) {
            int u = req[0];
            int v = req[1];
            int pu = uf.find(u);
            int pv = uf.find(v);

            bool canMakeFriend = true;

            // If they are not already in the same group
            if (pu != pv) {
                // Check every restriction
                for (auto &res : restrictions) {
                    int x = uf.find(res[0]);
                    int y = uf.find(res[1]);

                    // If current friend groups would connect a restricted pair
                    if ((pu == x && pv == y) || (pu == y && pv == x)) {
                        canMakeFriend = false;
                        break;
                    }
                }
            }

            result.push_back(canMakeFriend);

            // If allowed, union their sets
            if (canMakeFriend) {
                uf.unite(pu, pv);
            }
        }

        return result;
    }
};

