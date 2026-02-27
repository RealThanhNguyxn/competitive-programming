#include <bits/stdc++.h>
using namespace std;

class UnionFind {
public:
    vector<int> parent, size;
    UnionFind(int n) : parent(n), size(n,1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }
    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x != y) {
            parent[y] = x;
            size[x] += size[y];
        }
    }
};

class Solution {
public:
    int largestComponentSize(vector<int>& nums) {
        int maxVal = *max_element(nums.begin(), nums.end());
        UnionFind uf(maxVal + 1);

        // Connect numbers to their factors
        for (int num : nums) {
            for (int f = 2; f * f <= num; ++f) {
                if (num % f == 0) {
                    uf.unite(num, f);
                    uf.unite(num, num / f);
                }
            }
        }

        // Count component sizes
        unordered_map<int,int> count;
        int ans = 1;
        for (int num : nums) {
            int root = uf.find(num);
            ans = max(ans, ++count[root]);
        }

        return ans;
    }
};
