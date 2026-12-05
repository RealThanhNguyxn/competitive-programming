#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using namespace std;

int N, k_bits, M, high_bit;
vector<vector<pair<int, int>>> cache_adj;
vector<int> known_low;
vector<bool> has_high;

int ask(int u, int v) {
    // Look up in the shorter adjacency list for O(1) amortized caching
    const auto& lst = (cache_adj[u].size() <= cache_adj[v].size())
                          ? cache_adj[u]
                          : cache_adj[v];
    int target = (cache_adj[u].size() <= cache_adj[v].size()) ? v : u;
    for (const auto& p : lst) {
        if (p.first == target) return p.second;
    }

    cout << "? " << u << " " << v << endl;
    int res;
    if (!(cin >> res) || res == -1) {
        exit(0);
    }

    cache_adj[u].push_back({v, res});
    cache_adj[v].push_back({u, res});
    known_low[u] |= (res & M);
    known_low[v] |= (res & M);
    if (res >= high_bit) {
        has_high[u] = true;
        has_high[v] = true;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> N)) return 0;

    // Largest M = 2^k - 1 <= N
    k_bits = 0;
    while ((1 << (k_bits + 1)) - 1 <= N) {
        ++k_bits;
    }
    M = (1 << k_bits) - 1;
    high_bit = 1 << k_bits;

    cache_adj.assign(N + 1, {});
    known_low.assign(N + 1, 0);
    has_high.assign(N + 1, false);

    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
    vector<int> order(N);
    iota(order.begin(), order.end(), 1);
    shuffle(order.begin(), order.end(), rng);

    // Pass 1: Randomized pair-elimination to find idx_M
    int a = -1, b = -1, x = 0;
    int idx_M = -1;
    vector<int> survivors;
    int max_dup = N - high_bit; // values r in [1, max_dup] also have high_bit + r <= N

    for (int c : order) {
        if (a == -1) {
            a = c;
            continue;
        }
        if (b == -1) {
            b = c;
            x = ask(a, b) & M;
            if (known_low[a] == M) { idx_M = a; break; }
            if (known_low[b] == M) { idx_M = b; break; }
            if (N == M && x == 0) {
                a = -1;
                b = -1;
            }
            continue;
        }

        // Alternate a and b so idx_M is queried directly half the time
        swap(a, b);
        int y = ask(a, c) & M;
        if (known_low[a] == M) { idx_M = a; break; }
        if (known_low[c] == M) { idx_M = c; break; }

        if ((x & ~y) != 0) {
            // c is missing a bit that a and b share -> eliminate c
        } else if ((y & ~x) != 0) {
            // b is missing a bit that a and c share -> eliminate b
            b = c;
            x = y;
        } else {
            // x == y; break symmetry with b & c
            int z = ask(b, c) & M;
            if (known_low[b] == M) { idx_M = b; break; }
            if (known_low[c] == M) { idx_M = c; break; }

            if (z != x) {
                // z is a strict supermask of x -> eliminate a
                a = b;
                b = c;
                x = z;
            } else {
                // x == y == z
                if (x == 0 || x > max_dup) {
                    // None of a, b, c can be M
                    a = -1;
                    b = -1;
                } else {
                    survivors.push_back(a);
                    survivors.push_back(b);
                    survivors.push_back(c);
                    a = -1;
                    b = -1;
                }
            }
        }
    }

    // Resolve remaining candidates if idx_M wasn't identified early
    if (idx_M == -1) {
        if (a != -1) survivors.push_back(a);
        if (b != -1) survivors.push_back(b);

        vector<int> probe_order = order;
        shuffle(probe_order.begin(), probe_order.end(), rng);
        int ptr = 0;

        while ((int)survivors.size() > 1 && idx_M == -1) {
            // Pick a probe v not in survivors (if possible)
            int v = -1;
            while (ptr < N) {
                int cand = probe_order[ptr++];
                if (find(survivors.begin(), survivors.end(), cand) == survivors.end()) {
                    v = cand;
                    break;
                }
            }
            if (v == -1) {
                // Fallback for tiny N where all elements are in survivors
                v = survivors.back();
                int best_mask = 0;
                vector<int> vals(survivors.size(), 0);
                for (size_t i = 0; i + 1 < survivors.size(); ++i) {
                    vals[i] = ask(survivors[i], v) & M;
                    if (known_low[survivors[i]] == M) { idx_M = survivors[i]; break; }
                    if (known_low[v] == M) { idx_M = v; break; }
                    best_mask |= vals[i];
                }
                if (idx_M != -1) break;
                vector<int> next_s;
                for (size_t i = 0; i + 1 < survivors.size(); ++i) {
                    if (vals[i] == best_mask) next_s.push_back(survivors[i]);
                }
                next_s.push_back(v);
                survivors.swap(next_s);
                continue;
            }

            int best_mask = 0;
            vector<int> vals(survivors.size(), 0);
            for (size_t i = 0; i < survivors.size(); ++i) {
                vals[i] = ask(survivors[i], v) & M;
                if (known_low[survivors[i]] == M) { idx_M = survivors[i]; break; }
                best_mask |= vals[i];
            }
            if (idx_M != -1) break;

            vector<int> next_s;
            for (size_t i = 0; i < survivors.size(); ++i) {
                if (vals[i] == best_mask) next_s.push_back(survivors[i]);
            }
            survivors.swap(next_s);
        }
        if (idx_M == -1) idx_M = survivors[0];
    }

    // Pass 2: Query idx_M against all remaining indices to recover lower k bits
    vector<int> low(N + 1, 0), ans(N + 1, 0);
    low[idx_M] = M;
    ans[idx_M] = M;

    int idx_2k = -1;
    vector<vector<int>> by_low(M + 1);
    for (int i = 1; i <= N; ++i) {
        if (i == idx_M) continue;
        low[i] = ask(idx_M, i) & M;
        if (low[i] == 0) {
            idx_2k = i;
            ans[i] = high_bit;
        } else if (low[i] > max_dup) {
            ans[i] = low[i];
        } else {
            by_low[low[i]].push_back(i);
        }
    }

    // Pass 3: Resolve ambiguous pairs {r, 2^k + r} for 1 <= r <= N - 2^k
    for (int r = 1; r <= max_dup; ++r) {
        int u = by_low[r][0];
        int v = by_low[r][1];
        if (has_high[u]) {
            ans[u] = high_bit + r;
            ans[v] = r;
        } else if (has_high[v]) {
            ans[v] = high_bit + r;
            ans[u] = r;
        } else {
            int res = ask(idx_2k, u);
            if (res >= high_bit) {
                ans[u] = high_bit + r;
                ans[v] = r;
            } else {
                ans[u] = r;
                ans[v] = high_bit + r;
            }
        }
    }

    cout << "!";
    for (int i = 1; i <= N; ++i) {
        cout << " " << ans[i];
    }
    cout << endl;

    return 0;
}
