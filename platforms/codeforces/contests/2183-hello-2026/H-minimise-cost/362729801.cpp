#include <bits/stdc++.h>
using namespace std;

using i128 = __int128;

struct Node {
    i128 cost;
    int seg;
};

static inline bool node_lt(const Node& a, const Node& b) {
    if (a.cost != b.cost) return a.cost < b.cost;
    return a.seg < b.seg;
}
static inline bool node_ge(const Node& a, const Node& b) {
    if (a.cost != b.cost) return a.cost > b.cost;
    return a.seg > b.seg;
}

static inline string to_string_i128(i128 x) {
    if (x == 0) return "0";
    bool neg = false;
    if (x < 0) neg = true, x = -x;
    string s;
    while (x > 0) {
        int d = (int)(x % 10);
        s.push_back(char('0' + d));
        x /= 10;
    }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<long long> v(n + 1);
        for (int i = 1; i <= n; i++) cin >> v[i];
        sort(v.begin() + 1, v.end());

        vector<i128> pref(n + 1, 0);
        for (int i = 1; i <= n; i++) pref[i] = pref[i - 1] + (i128)v[i];

        if (k == 1) {
            i128 ans = (i128)n * pref[n];
            cout << to_string_i128(ans) << "\n";
            continue;
        }

        i128 ans = (i128)(n - k + 1) * pref[n - k + 1] + (pref[n] - pref[n - k + 1]);

        int p = 1;
        while (p <= n && v[p] <= 0) p++;
        while (p <= n) {
            i128 left = (i128)p * pref[p] - pref[p] + pref[p - 1];
            i128 right = (i128)(p - 1) * pref[p - 1];
            if (left < right) p++;
            else break;
        }
        p--;
        p = max(p, 1);

        if (n - p < k - 1) {
            cout << to_string_i128(ans) << "\n";
            continue;
        }

        vector<Node> dp(n + 1);
        vector<int> q(n + 2), lim(n + 2);
        dp[0] = {0, 0};
        q[1] = 0;

        auto calc = [&](int i, int j, i128 lambda) -> Node {
            Node res;
            res.cost = dp[j].cost + (i128)(i - j) * (pref[i] - pref[j]) - lambda;
            res.seg = dp[j].seg + 1;
            return res;
        };
        auto c2 = [&](int x, int i, int j, i128 lambda) -> bool {
            Node A = calc(x, j, lambda);
            Node B = calc(x, i, lambda);
            return node_ge(A, B);
        };
        auto find_first = [&](int i, int j, i128 lambda) -> int {
            int L = i, R = n, res = n + 1;
            while (L <= R) {
                int mid = (L + R) >> 1;
                if (c2(mid, i, j, lambda)) res = mid, R = mid - 1;
                else L = mid + 1;
            }
            return res;
        };

        auto ck = [&](i128 lambda) -> bool {
            int l = 1, r = 1;
            for (int i = p; i <= n; i++) {
                while (l < r && lim[l] <= i) l++;
                dp[i] = calc(i, q[l], lambda);

                while (l < r) {
                    int pos = find_first(i, q[r], lambda);
                    if (lim[r - 1] >= pos) r--;
                    else break;
                }
                lim[r] = find_first(i, q[r], lambda);
                q[++r] = i;
            }
            return dp[n].seg <= k;
        };

        i128 bound = (i128)n * (i128)n * (i128)1000000000;
        i128 lo = -bound, hi = bound, best = lo;
        while (lo <= hi) {
            i128 mid = (lo + hi) / 2;
            if (ck(mid)) best = mid, lo = mid + 1;
            else hi = mid - 1;
        }
        ck(best);
        ans = min(ans, (i128)k * best + dp[n].cost);

        cout << to_string_i128(ans) << "\n";
    }
    return 0;
}
