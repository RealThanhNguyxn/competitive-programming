#include <bits/stdc++.h>
using namespace std;

class Solution {
    struct DSU {
        vector<int> p, r;
        DSU(int n = 0) { init(n); }
        void init(int n) {
            p.resize(n);
            r.assign(n, 0);
            iota(p.begin(), p.end(), 0);
        }
        int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
        void unite(int a, int b) {
            a = find(a); b = find(b);
            if (a == b) return;
            if (r[a] < r[b]) swap(a, b);
            p[b] = a;
            if (r[a] == r[b]) r[a]++;
        }
    };

public:
    vector<vector<int>> matrixRankTransform(vector<vector<int>>& matrix) {
        int m = (int)matrix.size();
        int n = (int)matrix[0].size();

        vector<tuple<int,int,int>> cells;
        cells.reserve((size_t)m * n);
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                cells.emplace_back(matrix[i][j], i, j);

        sort(cells.begin(), cells.end());

        vector<int> rowRank(m, 0), colRank(n, 0);
        vector<vector<int>> ans(m, vector<int>(n, 0));

        int idx = 0;
        while (idx < (int)cells.size()) {
            int val = get<0>(cells[idx]);
            int j = idx;
            while (j < (int)cells.size() && get<0>(cells[j]) == val) j++;

            DSU dsu(m + n);
            for (int k = idx; k < j; ++k) {
                int r = get<1>(cells[k]);
                int c = get<2>(cells[k]);
                dsu.unite(r, m + c);
            }

            unordered_map<int,int> base;
            base.reserve((j - idx) * 2);
            base.max_load_factor(0.7f);

            for (int k = idx; k < j; ++k) {
                int r = get<1>(cells[k]);
                int c = get<2>(cells[k]);
                int root = dsu.find(r);
                int b = max(rowRank[r], colRank[c]);
                auto it = base.find(root);
                if (it == base.end()) base.emplace(root, b);
                else it->second = max(it->second, b);
            }

            for (int k = idx; k < j; ++k) {
                int r = get<1>(cells[k]);
                int c = get<2>(cells[k]);
                int root = dsu.find(r);
                ans[r][c] = base[root] + 1;
            }

            for (int k = idx; k < j; ++k) {
                int r = get<1>(cells[k]);
                int c = get<2>(cells[k]);
                rowRank[r] = max(rowRank[r], ans[r][c]);
                colRank[c] = max(colRank[c], ans[r][c]);
            }

            idx = j;
        }

        return ans;
    }
};

