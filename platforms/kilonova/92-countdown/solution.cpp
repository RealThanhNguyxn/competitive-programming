#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;

struct State {
    long long val;
    char op;
    int l_mask, l_idx;
    int r_mask, r_idx;

    bool operator<(const State& other) const {
        return val < other.val;
    }
};

vector<State> dp[64];

string build_expr(int mask, int idx, bool is_root = true) {
    const State& s = dp[mask][idx];
    if (s.op == 0) {
        return to_string(s.val);
    }
    string left_str = build_expr(s.l_mask, s.l_idx, false);
    string right_str = build_expr(s.r_mask, s.r_idx, false);
    string res = left_str + s.op + right_str;
    return is_root ? res : "(" + res + ")";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long long a[6];
    for (int i = 0; i < 6; ++i) {
        if (!(cin >> a[i])) return 0;
        dp[1 << i].push_back({a[i], 0, 0, -1, 0, -1});
    }

    vector<int> masks_by_cnt[7];
    for (int m = 1; m < 64; ++m) {
        masks_by_cnt[__builtin_popcount(m)].push_back(m);
    }

    unordered_map<long long, pair<int, int>> best_sol;
    for (int i = 0; i < 6; ++i) {
        int m = 1 << i;
        if (best_sol.find(a[i]) == best_sol.end()) {
            best_sol[a[i]] = {m, 0};
        }
    }

    for (int cnt = 2; cnt <= 6; ++cnt) {
        for (int mask : masks_by_cnt[cnt]) {
            for (int sub = (mask - 1) & mask; sub > 0; sub = (sub - 1) & mask) {
                int rem = mask ^ sub;

                if (sub < rem) {
                    for (int i = 0; i < (int)dp[sub].size(); ++i) {
                        for (int j = 0; j < (int)dp[rem].size(); ++j) {
                            long long v1 = dp[sub][i].val;
                            long long v2 = dp[rem][j].val;

                            dp[mask].push_back({v1 + v2, '+', sub, i, rem, j});
                            if (v1 > 1 && v2 > 1) {
                                dp[mask].push_back({v1 * v2, '*', sub, i, rem, j});
                            }
                        }
                    }
                }

                for (int i = 0; i < (int)dp[sub].size(); ++i) {
                    for (int j = 0; j < (int)dp[rem].size(); ++j) {
                        long long v1 = dp[sub][i].val;
                        long long v2 = dp[rem][j].val;

                        if (v1 > v2) {
                            dp[mask].push_back({v1 - v2, '-', sub, i, rem, j});
                        }
                        if (v2 > 1 && v1 % v2 == 0) {
                            dp[mask].push_back({v1 / v2, '/', sub, i, rem, j});
                        }
                    }
                }
            }

            sort(dp[mask].begin(), dp[mask].end());
            dp[mask].erase(unique(dp[mask].begin(), dp[mask].end(), [](const State& x, const State& y) {
                return x.val == y.val;
            }), dp[mask].end());

            for (int i = 0; i < (int)dp[mask].size(); ++i) {
                long long val = dp[mask][i].val;
                if (best_sol.find(val) == best_sol.end()) {
                    best_sol[val] = {mask, i};
                }
            }
        }
    }

    int m;
    if (cin >> m) {
        while (m--) {
            long long x;
            cin >> x;
            auto it = best_sol.find(x);
            if (it == best_sol.end()) {
                cout << "IMPOSSIBLE\n";
            } else {
                int mask = it->second.first;
                int idx = it->second.second;
                cout << __builtin_popcount(mask) << " " << build_expr(mask, idx) << "\n";
            }
        }
    }

    return 0;
}
