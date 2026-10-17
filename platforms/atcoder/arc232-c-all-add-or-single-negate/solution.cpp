
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll INF = (1LL << 60);

ll absll(ll x) {
    return x >= 0 ? x : -x;
}

int parity(ll x) {
    return (int)((x % 2 + 2) % 2);
}

// Hungarian Algorithm: minimum-cost perfect matching.
// Cost matrix uses indices from 1 to n.
ll hungarian(const vector<vector<ll>>& cost) {
    int n = (int)cost.size() - 1;

    vector<ll> u(n + 1), v(n + 1);
    vector<int> p(n + 1), way(n + 1);

    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;

        vector<ll> minv(n + 1, INF);
        vector<bool> used(n + 1, false);

        do {
            used[j0] = true;

            int i0 = p[j0];
            ll delta = INF;
            int j1 = 0;

            for (int j = 1; j <= n; ++j) {
                if (used[j]) continue;

                ll cur = cost[i0][j] - u[i0] - v[j];

                if (cur < minv[j]) {
                    minv[j] = cur;
                    way[j] = j0;
                }

                if (minv[j] < delta) {
                    delta = minv[j];
                    j1 = j;
                }
            }

            for (int j = 0; j <= n; ++j) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }

            j0 = j1;
        } while (p[j0] != 0);

        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }

    return -v[0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        vector<ll> A(N + 1), B(N + 1);

        for (int i = 1; i <= N; ++i) {
            cin >> A[i];
        }

        for (int j = 1; j <= N; ++j) {
            cin >> B[j];
        }

        // Group absolute values by parity.
        vector<ll> X[2], Y[2];

        for (int i = 1; i <= N; ++i) {
            X[parity(A[i])].push_back(absll(A[i]));
            Y[parity(B[i])].push_back(absll(B[i]));
        }

        // minS[p] = minimum number of additions
        // for a valid solution where s % 2 == p.
        ll minS[2] = {INF, INF};

        for (int p = 0; p < 2; ++p) {
            bool ok = true;
            ll need = 0;

            for (int q = 0; q < 2; ++q) {
                vector<ll> x = X[q];
                vector<ll> y = Y[q ^ p];

                if (x.size() != y.size()) {
                    ok = false;
                    break;
                }

                sort(x.begin(), x.end());
                sort(y.begin(), y.end());

                for (int k = 0; k < (int)x.size(); ++k) {
                    need = max(need, absll(x[k] - y[k]));
                }
            }

            if (ok) {
                minS[p] = need;
            }
        }

        ll lower = min(minS[0], minS[1]);

        if (lower == INF) {
            cout << -1 << '\n';
            continue;
        }

        ll ans = INF;

        // There is an optimal solution with
        // s <= lower + 2 * N.
        for (ll s = lower; s <= lower + 2LL * N; ++s) {
            int p = (int)(s % 2);

            // No perfect matching is possible for this parity,
            // or s is smaller than its minimum feasible value.
            if (minS[p] == INF || s < minS[p]) {
                continue;
            }

            vector<vector<ll>> cost(
                N + 1, vector<ll>(N + 1, INF)
            );

            for (int i = 1; i <= N; ++i) {
                for (int j = 1; j <= N; ++j) {
                    // Parity must match after s additions.
                    if ((parity(A[i]) ^ p) != parity(B[j])) {
                        continue;
                    }

                    // Absolute values cannot differ too much.
                    if (absll(absll(A[i]) - absll(B[j])) > s) {
                        continue;
                    }

                    // Minimum number of sign flips for this pair.
                    if (B[j] - A[i] == s) {
                        cost[i][j] = 0;
                    } else if (absll(B[j] + A[i]) <= s) {
                        cost[i][j] = 1;
                    } else {
                        cost[i][j] = 2;
                    }
                }
            }

            ll flips = hungarian(cost);
            ans = min(ans, s + flips);
        }

        cout << ans << '\n';
    }

    return 0;
}
