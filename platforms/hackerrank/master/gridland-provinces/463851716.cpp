#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
using ll = long long;

const ll M1 = 1000000007;
const ll M2 = 1000000009;
const ll B1 = 313;
const ll B2 = 317;

ll P1[2005], P2[2005];
bool initialized = false;

void init_powers() {
    if (initialized) return;
    P1[0] = 1; P2[0] = 1;
    for (int i = 1; i <= 2000; ++i) {
        P1[i] = (P1[i - 1] * B1) % M1;
        P2[i] = (P2[i - 1] * B2) % M2;
    }
    initialized = true;
}

struct HashNode {
    ll h1, h2;
    int len;
};

// Combine two string hashes in O(1)
HashNode concat(HashNode a, HashNode b) {
    if (a.len == 0) return b;
    if (b.len == 0) return a;
    HashNode res;
    res.len = a.len + b.len;
    res.h1 = (a.h1 * P1[b.len] + b.h1) % M1;
    res.h2 = (a.h2 * P2[b.len] + b.h2) % M2;
    return res;
}

// Pack 2 hashes into a single 64-bit integer for blazing fast sorting
uint64_t get_combined(HashNode node) {
    return (uint64_t(node.h1) << 32) | uint32_t(node.h2);
}

struct RollingHash {
    vector<ll> h1, h2;
    int n;
    
    RollingHash() {}
    RollingHash(const string& s) {
        n = s.length();
        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            h1[i + 1] = (h1[i] * B1 + s[i]) % M1;
            h2[i + 1] = (h2[i] * B2 + s[i]) % M2;
        }
    }
    
    HashNode get(int l, int r) {
        if (l > r) return {0, 0, 0};
        int len = r - l + 1;
        ll v1 = (h1[r + 1] - h1[l] * P1[len]) % M1;
        if (v1 < 0) v1 += M1;
        ll v2 = (h2[r + 1] - h2[l] * P2[len]) % M2;
        if (v2 < 0) v2 += M2;
        return {v1, v2, len};
    }
};

void solve() {
    int N;
    if (!(cin >> N)) return;
    string s[2];
    cin >> s[0] >> s[1];
    
    if (N == 0) {
        cout << 0 << "\n";
        return;
    }

    string rev_s[2] = {s[0], s[1]};
    reverse(rev_s[0].begin(), rev_s[0].end());
    reverse(rev_s[1].begin(), rev_s[1].end());

    RollingHash H_F[2], H_R[2], H_ZR[2], H_ZL[2];
    
    H_F[0] = RollingHash(s[0]);
    H_F[1] = RollingHash(s[1]);
    H_R[0] = RollingHash(rev_s[0]);
    H_R[1] = RollingHash(rev_s[1]);

    // Build ZigZag Right Patterns
    string zr0 = "", zr1 = "";
    for (int c = 0; c < N; ++c) {
        if (c % 2 == 0) {
            zr0 += s[0][c]; zr0 += s[1][c];
            zr1 += s[1][c]; zr1 += s[0][c];
        } else {
            zr0 += s[1][c]; zr0 += s[0][c];
            zr1 += s[0][c]; zr1 += s[1][c];
        }
    }
    H_ZR[0] = RollingHash(zr0);
    H_ZR[1] = RollingHash(zr1);

    // Build ZigZag Left Patterns
    string zl0 = "", zl1 = "";
    for (int c = N - 1; c >= 0; --c) {
        int dist = N - 1 - c;
        if (dist % 2 == 0) {
            zl0 += s[0][c]; zl0 += s[1][c];
            zl1 += s[1][c]; zl1 += s[0][c];
        } else {
            zl0 += s[1][c]; zl0 += s[0][c];
            zl1 += s[0][c]; zl1 += s[1][c];
        }
    }
    H_ZL[0] = RollingHash(zl0);
    H_ZL[1] = RollingHash(zl1);

    // O(1) Fetchers
    auto get_LeftLoop = [&](int i, int r) -> HashNode {
        HashNode partA = H_R[r].get(N - 1 - i, N - 1);
        HashNode partB = H_F[1 - r].get(0, i);
        return concat(partA, partB);
    };

    auto get_RightLoop = [&](int i, int r) -> HashNode {
        HashNode partA = H_F[r].get(i, N - 1);
        HashNode partB = H_R[1 - r].get(0, N - 1 - i);
        return concat(partA, partB);
    };

    auto get_ZigZagRight = [&](int sc, int ec, int sr) -> HashNode {
        if (sc > ec) return {0, 0, 0};
        int type = (sc % 2 == sr) ? 0 : 1;
        return H_ZR[type].get(2 * sc, 2 * ec + 1);
    };

    auto get_ZigZagLeft = [&](int sc, int ec, int sr) -> HashNode {
        if (sc < ec) return {0, 0, 0};
        int dist = N - 1 - sc;
        int type = (dist % 2 == sr) ? 0 : 1;
        return H_ZL[type].get(2 * dist, 2 * (N - 1 - ec) + 1);
    };

    vector<uint64_t> paths;
    paths.reserve(2 * N * N + 10);

    // 1. Traverse Left-to-Right paths
    for (int i = -1; i < N; ++i) {
        for (int j = i + 1; j <= N; ++j) {
            for (int r = 0; r < 2; ++r) {
                HashNode h = {0, 0, 0};
                int R = r;
                
                if (i >= 0) {
                    h = get_LeftLoop(i, r);
                    R = 1 - r;
                }
                if (j - 1 >= i + 1) {
                    HashNode zz = get_ZigZagRight(i + 1, j - 1, R);
                    h = concat(h, zz);
                    int k = (j - 1) - (i + 1) + 1;
                    if (k % 2 != 0) R = 1 - R;
                }
                if (j < N) {
                    HashNode rl = get_RightLoop(j, R);
                    h = concat(h, rl);
                }
                if (h.len == 2 * N) {
                    paths.push_back(get_combined(h));
                }
            }
        }
    }

    // 2. Traverse Right-to-Left paths
    for (int i = 0; i <= N; ++i) {
        for (int j = i - 1; j >= -1; --j) {
            for (int r = 0; r < 2; ++r) {
                HashNode h = {0, 0, 0};
                int R = r;
                
                if (i < N) {
                    h = get_RightLoop(i, r);
                    R = 1 - r;
                }
                if (i - 1 >= j + 1) {
                    HashNode zz = get_ZigZagLeft(i - 1, j + 1, R);
                    h = concat(h, zz);
                    int k = (i - 1) - (j + 1) + 1;
                    if (k % 2 != 0) R = 1 - R;
                }
                if (j >= 0) {
                    HashNode ll = get_LeftLoop(j, R);
                    h = concat(h, ll);
                }
                if (h.len == 2 * N) {
                    paths.push_back(get_combined(h));
                }
            }
        }
    }

    // Fast deduplication
    sort(paths.begin(), paths.end());
    paths.erase(unique(paths.begin(), paths.end()), paths.end());
    
    cout << paths.size() << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    init_powers();
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
