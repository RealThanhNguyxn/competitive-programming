class Solution {
public:
    vector<int> seg;
    int n;

    void build(vector<int>& heights) {
        n = heights.size();
        seg.assign(4 * n, 0);
        buildTree(heights, 0, 0, n - 1);
    }

    void buildTree(vector<int>& heights, int idx, int l, int r) {
        if (l == r) {
            seg[idx] = heights[l];
            return;
        }
        int mid = (l + r) / 2;
        buildTree(heights, 2*idx+1, l, mid);
        buildTree(heights, 2*idx+2, mid+1, r);
        seg[idx] = max(seg[2*idx+1], seg[2*idx+2]);
    }

    // Find first position >= ql with value > target
    int queryFirstGreater(int idx, int l, int r, int ql, int target) {
        if (r < ql || seg[idx] <= target) return -1;
        if (l == r) return l;

        int mid = (l + r) / 2;

        int left = queryFirstGreater(2*idx+1, l, mid, ql, target);
        if (left != -1) return left;

        return queryFirstGreater(2*idx+2, mid+1, r, ql, target);
    }

    vector<int> leftmostBuildingQueries(vector<int>& heights, vector<vector<int>>& queries) {
        build(heights);

        int m = queries.size();
        vector<int> ans(m);

        for (int i = 0; i < m; i++) {
            int a = queries[i][0];
            int b = queries[i][1];

            if (a > b) swap(a, b);

            if (a == b) {
                ans[i] = b;
            }
            else if (heights[a] < heights[b]) {
                ans[i] = b;
            }
            else {
                ans[i] = queryFirstGreater(0, 0, n-1, b+1, heights[a]);
            }
        }

        return ans;
    }
};
