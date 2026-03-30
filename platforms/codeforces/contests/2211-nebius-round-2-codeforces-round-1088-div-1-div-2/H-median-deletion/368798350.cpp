#include <bits/stdc++.h>
using namespace std;

struct SparseMinMax {
    int n, LG;
    vector<int> lg;
    vector<vector<int>> mn, mx;

    SparseMinMax() {}
    SparseMinMax(const vector<int>& a) { build(a); }

    void build(const vector<int>& a) {
        n = (int)a.size();
        LG = 1;
        while ((1 << LG) <= n) ++LG;

        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) lg[i] = lg[i / 2] + 1;

        mn.assign(LG, vector<int>(n));
        mx.assign(LG, vector<int>(n));

        for (int i = 0; i < n; ++i) {
            mn[0][i] = a[i];
            mx[0][i] = a[i];
        }

        for (int k = 1; k < LG; ++k) {
            int len = 1 << k;
            int half = len >> 1;
            for (int i = 0; i + len <= n; ++i) {
                mn[k][i] = min(mn[k - 1][i], mn[k - 1][i + half]);
                mx[k][i] = max(mx[k - 1][i], mx[k - 1][i + half]);
            }
        }
    }

    int getMin(int l, int r) const {
        int k = lg[r - l + 1];
        return min(mn[k][l], mn[k][r - (1 << k) + 1]);
    }

    int getMax(int l, int r) const {
        int k = lg[r - l + 1];
        return max(mx[k][l], mx[k][r - (1 << k) + 1]);
    }
};

static vector<int> get_default_case(const vector<int>& p) {
    int n = (int)p.size();
    vector<int> pos(n + 1);
    for (int i = 0; i < n; ++i) pos[p[i]] = i;

    vector<int> ans(n, 5);

    int pos1 = pos[1], posn = pos[n];
    if (pos1 > posn) return ans; // handled by symmetry outside

    vector<int> prefMinPos(n), prefMaxPos(n), suffMinPos(n), suffMaxPos(n);
    prefMinPos[0] = prefMaxPos[0] = 0;
    for (int i = 1; i < n; ++i) {
        prefMinPos[i] = prefMinPos[i - 1];
        if (p[i] < p[prefMinPos[i]]) prefMinPos[i] = i;

        prefMaxPos[i] = prefMaxPos[i - 1];
        if (p[i] > p[prefMaxPos[i]]) prefMaxPos[i] = i;
    }

    suffMinPos[n - 1] = suffMaxPos[n - 1] = n - 1;
    for (int i = n - 2; i >= 0; --i) {
        suffMinPos[i] = suffMinPos[i + 1];
        if (p[i] < p[suffMinPos[i]]) suffMinPos[i] = i;

        suffMaxPos[i] = suffMaxPos[i + 1];
        if (p[i] > p[suffMaxPos[i]]) suffMaxPos[i] = i;
    }

    SparseMinMax st(p);

    for (int i = pos1; i < n; ++i) {
        if (p[i] == 1 || p[i] == n) {
            ans[i] = 2;
            continue;
        }

        if (i == 0 || i == n - 1) {
            ans[i] = 3;
            continue;
        }

        int a = prefMinPos[i];
        int b = prefMaxPos[i];
        int c = suffMinPos[i];
        int d = suffMaxPos[i];

        int l = max(a, b);
        int r = min(c, d);

        int rangeMin = st.getMin(l, r);
        int rangeMax = st.getMax(l, r);

        // Decide whether answer is <= 4
        if (l == i && r == i) {
            ans[i] = 3;
            continue;
        }

        if (l == i || r == i) ans[i] = 4;
        if (abs(p[r] - p[l]) != rangeMax - rangeMin) ans[i] = 4;

        if (ans[i] != 4) continue; // remains 5

        // Now decide whether 4 can be improved to 3
        if (i < posn) {
            // case: pos1 < i < posn
            if (b < pos1) continue;
            if (c > posn) continue;
            ans[i] = 3;
            continue;
        }

        // case: pos1 < posn < i
        if (suffMinPos[i] == i) {
            ans[i] = 3;
            continue;
        }

        if (st.getMin(l, i) > p[suffMinPos[i]]) continue;

        if (r == i) {
            ans[i] = 3;
            continue;
        }

        if (c < d) {
            ans[i] = 3;
            continue;
        }

        // hard subcase [1, n, p[i], H, L]
        int kVal = st.getMin(posn, i);
        int k = pos[kVal];
        int jVal = st.getMax(k, i);
        int j = pos[jVal];

        if (p[k] < p[c] && p[d] < p[j]) ans[i] = 3;
    }

    for (int &x : ans) x = min(x, n);
    return ans;
}

static vector<int> solve_one(vector<int> p) {
    int n = (int)p.size();
    vector<int> ans(n, n);

    for (int rev = 0; rev < 2; ++rev) {
        for (int inv = 0; inv < 2; ++inv) {
            vector<int> cur = get_default_case(p);

            if (rev) reverse(cur.begin(), cur.end());
            for (int i = 0; i < n; ++i) ans[i] = min(ans[i], cur[i]);

            for (int &x : p) x = n + 1 - x; // invert values
        }
        reverse(p.begin(), p.end());
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> p(n);
        for (int i = 0; i < n; ++i) cin >> p[i];

        vector<int> ans = solve_one(p);
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }
    return 0;
}