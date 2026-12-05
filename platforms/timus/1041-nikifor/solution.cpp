#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

struct VecItem {
    int id;
    int cost;
    vector<int> coords;
};

long long mod_pow(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

struct Result {
    bool ok = false;
    long long cost = 0;
    vector<int> indices;
};

Result solve_mod(const vector<VecItem>& items, int N, long long mod) {
    vector<vector<long long>> basis(N);
    vector<bool> has_basis(N, false);

    Result res;
    res.indices.reserve(N);

    for (const auto& item : items) {
        if ((int)res.indices.size() == N) break;

        vector<long long> v(N);
        for (int j = 0; j < N; ++j) {
            v[j] = item.coords[j] % mod;
            if (v[j] < 0) v[j] += mod;
        }

        bool inserted = false;
        for (int col = 0; col < N; ++col) {
            if (v[col] == 0) continue;

            if (has_basis[col]) {
                long long factor = v[col];
                for (int j = col; j < N; ++j) {
                    v[j] = (v[j] - factor * basis[col][j]) % mod;
                    if (v[j] < 0) v[j] += mod;
                }
            } else {
                long long inv = mod_pow(v[col], mod - 2, mod);
                for (int j = col; j < N; ++j) {
                    v[j] = (v[j] * inv) % mod;
                }
                basis[col] = move(v);
                has_basis[col] = true;
                inserted = true;
                break;
            }
        }

        if (inserted) {
            res.cost += item.cost;
            res.indices.push_back(item.id);
        }
    }

    if ((int)res.indices.size() == N) {
        res.ok = true;
        sort(res.indices.begin(), res.indices.end());
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M, N;
    if (!(cin >> M >> N)) return 0;

    vector<VecItem> items(M);
    for (int i = 0; i < M; ++i) {
        items[i].id = i + 1;
        items[i].coords.resize(N);
        for (int j = 0; j < N; ++j) {
            cin >> items[i].coords[j];
        }
    }
    for (int i = 0; i < M; ++i) {
        cin >> items[i].cost;
    }

    sort(items.begin(), items.end(), [](const VecItem& a, const VecItem& b) {
        if (a.cost != b.cost) return a.cost < b.cost;
        return a.id < b.id;
    });

    const long long PRIMES[2] = {1000000007LL, 1000000009LL};
    Result best;

    for (long long p : PRIMES) {
        Result cur = solve_mod(items, N, p);
        if (!cur.ok) continue;
        if (!best.ok || cur.cost < best.cost ||
            (cur.cost == best.cost && cur.indices < best.indices)) {
            best = move(cur);
        }
    }

    if (!best.ok) {
        cout << 0 << "\n";
    } else {
        cout << best.cost << "\n";
        for (int idx : best.indices) {
            cout << idx << "\n";
        }
    }

    return 0;
}
