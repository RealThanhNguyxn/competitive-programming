class DSU {
public:
    vector<int> parent, sz;

    DSU(int n) : parent(n), sz(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;

        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    }
};

class Solution {
public:
    int minimumHammingDistance(vector<int>& source, vector<int>& target,
                               vector<vector<int>>& allowedSwaps) {
        int n = (int)source.size();
        DSU dsu(n);

        for (const auto& e : allowedSwaps) {
            dsu.unite(e[0], e[1]);
        }

        // Constraints guarantee source[i], target[i] <= 1e5.
        // Use (root, value) -> count difference:
        // +1 from source, -1 from target.
        static const long long BASE = 100001LL;

        unordered_map<long long, int> diff;
        diff.reserve((size_t)n * 2);
        diff.max_load_factor(0.7f);

        auto encode = [&](int root, int value) -> long long {
            return 1LL * root * BASE + value;
        };

        for (int i = 0; i < n; ++i) {
            int root = dsu.find(i);
            ++diff[encode(root, source[i])];
            --diff[encode(root, target[i])];
        }

        int answer = 0;
        for (const auto& [key, cnt] : diff) {
            if (cnt > 0) answer += cnt;
        }

        return answer;
    }
};
