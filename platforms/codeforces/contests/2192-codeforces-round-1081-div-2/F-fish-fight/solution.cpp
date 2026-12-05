#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1'000'000'007;
static const int INV2 = (MOD + 1) / 2;

inline void addmod(int &a, int b) {
    a += b;
    if (a >= MOD) a -= MOD;
}
inline int mulmod(long long a, long long b) {
    return int((a * b) % MOD);
}

struct FishDP {
    int n, s;
    const vector<long long> &a, &b, &pref;
    vector<vector<int>> dp; // dp[k][l] for interval [l, l+k]

    FishDP(int n_, int s_, const vector<long long>& a_, const vector<long long>& b_, const vector<long long>& pref_)
        : n(n_), s(s_), a(a_), b(b_), pref(pref_) {
        dp.resize(n);
        for (int k = 0; k < n; ++k) dp[k].assign(n - k + 2, 0);
        build();
    }

    inline long long size_on(int l, int r) const {
        return a[s] + (pref[r] - pref[l - 1]) - b[s];
    }

    inline tuple<bool,bool,int> can_info(int k, int l) const {
        int r = l + k;
        long long sz = size_on(l, r);
        bool canL = (l > 1 && sz >= a[l - 1]);
        bool canR = (r < n && sz >= a[r + 1]);
        return {canL, canR, int(canL) + int(canR)};
    }

    void build() {
        dp[0][s] = 1;
        for (int k = 0; k <= n - 2; ++k) {
            int lmin = max(1, s - k);
            int lmax = min(s, n - k);
            for (int l = lmin; l <= lmax; ++l) {
                int p = dp[k][l];
                if (!p) continue;

                auto [canL, canR, cnt] = can_info(k, l);
                if (cnt == 0) continue;

                if (canL) {
                    int v = (cnt == 2 ? mulmod(p, INV2) : p);
                    addmod(dp[k + 1][l - 1], v);
                }
                if (canR) {
                    int v = (cnt == 2 ? mulmod(p, INV2) : p);
                    addmod(dp[k + 1][l], v);
                }
            }
        }
    }
};

int solve_one(int n, int x, int y, vector<long long> a, vector<long long> b) {
    // Mirror to ensure x < y (logic simpler).
    if (x > y) {
        vector<long long> na(n + 1), nb(n + 1);
        for (int i = 1; i <= n; ++i) {
            na[i] = a[n + 1 - i];
            nb[i] = b[n + 1 - i];
        }
        a.swap(na);
        b.swap(nb);
        x = n + 1 - x;
        y = n + 1 - y;
    }

    vector<long long> pref(n + 1, 0);
    for (int i = 1; i <= n; ++i) pref[i] = pref[i - 1] + b[i];

    FishDP A(n, x, a, b, pref);
    FishDP B(n, y, a, b, pref);

    // Prefix sums on Alice diagonals: prefA[k][t] = sum_{l <= t} A.dp[k][l]
    vector<vector<int>> prefA(n);
    for (int k = 0; k < n; ++k) {
        prefA[k].assign(n - k + 2, 0);
        for (int l = 1; l <= n - k; ++l) {
            int v = prefA[k][l - 1] + A.dp[k][l];
            if (v >= MOD) v -= MOD;
            prefA[k][l] = v;
        }
    }

    // Phase 2 DP: dp2[c][la]
    // c = total turns played (Alice+Bob), and intervals are adjacent.
    vector<vector<int>> dp2(n + 1, vector<int>(n + 2, 0));
    int ans = 0;

    if (x + 1 == y) {
        // Already adjacent at start.
        dp2[0][x] = 1;
    } else {
        // Phase 1:
        // 1) Bob dies before adjacency -> direct contribution to Alice win
        // 2) Seed phase2 when adjacency is created by Bob's move
        for (int kB = 0; kB < n; ++kB) {
            int lbmin = max(1, y - kB);
            int lbmax = min(y, n - kB);
            for (int lb = lbmin; lb <= lbmax; ++lb) {
                int pB = B.dp[kB][lb];
                if (!pB) continue;

                auto [canL, canR, cntB] = B.can_info(kB, lb);

                // Bob to move and cannot eat -> Bob dies, Alice wins if still alive and not adjacent.
                if (cntB == 0) {
                    int kA = kB + 1; // Alice has played one more turn than Bob
                    if (kA < n) {
                        int t = lb - kA - 2; // need ra = la+kA <= lb-2 => la <= t
                        if (t >= 1) {
                            int limit = min(t, n - kA);
                            if (limit >= 1) {
                                int probA = prefA[kA][limit];
                                ans = (ans + 1LL * pB * probA) % MOD;
                            }
                        }
                    }
                }

                // Bob creates adjacency by eating left outer fish
                if (canL) {
                    int kA = kB + 1;
                    if (kA < n) {
                        int la = lb - kA - 2; // before Bob move: lb = ra+2, ra=la+kA
                        if (1 <= la && la <= n - kA) {
                            int pA = A.dp[kA][la];
                            if (pA) {
                                int moveProb = (cntB == 2 ? mulmod(pB, INV2) : pB);
                                int add = mulmod(pA, moveProb);
                                int c = 2 * kA; // after Bob move
                                if (c <= n - 2) addmod(dp2[c][la], add);
                            }
                        }
                    }
                }
            }
        }

        // Seed phase2 when adjacency is created by Alice's move
        for (int kA = 0; kA < n; ++kA) {
            int lamin = max(1, x - kA);
            int lamax = min(x, n - kA);
            for (int la = lamin; la <= lamax; ++la) {
                int pA = A.dp[kA][la];
                if (!pA) continue;

                auto [canL, canR, cntA] = A.can_info(kA, la);
                if (!canR) continue;

                int kB = kA; // Alice is to move when turns are equal
                int lb = la + kA + 2; // before Alice move gap must be exactly 2
                if (1 <= lb && lb <= n - kB) {
                    int pB = B.dp[kB][lb];
                    if (pB) {
                        int moveProb = (cntA == 2 ? mulmod(pA, INV2) : pA);
                        int add = mulmod(moveProb, pB);
                        int c = 2 * kA + 1; // after Alice move
                        if (c <= n - 2) addmod(dp2[c][la], add);
                    }
                }
            }
        }
    }

    auto sumGrow = [&](int l, int r) -> long long {
        return pref[r] - pref[l - 1];
    };

    // Phase 2 transitions (adjacent intervals only)
    for (int c = 0; c <= n - 2; ++c) {
        int kA = (c + 1) / 2;
        int kB = c / 2;

        for (int la = 1; la <= n; ++la) {
            int p = dp2[c][la];
            if (!p) continue;

            int ra = la + kA;
            int lb = ra + 1;
            int rb = lb + kB;

            if (!(1 <= la && ra < lb && rb <= n)) continue;
            if (!(la <= x && x <= ra && lb <= y && y <= rb)) continue;

            long long szA = a[x] + sumGrow(la, ra) - b[x];
            long long szB = a[y] + sumGrow(lb, rb) - b[y];

            if ((c & 1) == 0) {
                // Alice's turn
                bool canOuter = (la > 1 && szA >= a[la - 1]);
                bool canEatBob = (szA >= szB);
                int cnt = int(canOuter) + int(canEatBob);

                if (cnt == 0) {
                    // Alice dies -> no contribution
                    continue;
                }

                int each = (cnt == 2 ? mulmod(p, INV2) : p);

                if (canEatBob) {
                    ans += each;
                    if (ans >= MOD) ans -= MOD;
                }
                if (canOuter && c + 1 <= n - 2) {
                    addmod(dp2[c + 1][la - 1], each);
                }

            } else {
                // Bob's turn
                bool canOuter = (rb < n && szB >= a[rb + 1]);
                bool canEatAlice = (szB >= szA);
                int cnt = int(canOuter) + int(canEatAlice);

                if (cnt == 0) {
                    // Bob dies -> Alice wins
                    ans += p;
                    if (ans >= MOD) ans -= MOD;
                    continue;
                }

                int each = (cnt == 2 ? mulmod(p, INV2) : p);

                // If Bob eats Alice -> Alice loses (ignore)
                if (canOuter && c + 1 <= n - 2) {
                    addmod(dp2[c + 1][la], each);
                }
            }
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, x, y;
        cin >> n;
        cin >> x >> y;
        vector<long long> a(n + 1), b(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        for (int i = 1; i <= n; ++i) cin >> b[i];

        cout << solve_one(n, x, y, a, b) << '\n';
    }
    return 0;
}