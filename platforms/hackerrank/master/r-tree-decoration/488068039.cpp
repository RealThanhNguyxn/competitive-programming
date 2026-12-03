#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000009LL;
const int MAX_S = 20;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, F;
    long long K;
    if (!(cin >> N >> K >> F)) return 0;
    vector<int> faces(F);
    for (int i = 0; i < F; ++i) cin >> faces[i];
    vector<vector<int>> children(N + 1);
    for (int v = 2; v <= N; ++v) {
        int parent;
        cin >> parent;
        children[parent].push_back(v);
    }

    // Rotation cycle counts on faces for each Platonic solid:
    // map faces -> list of (cycle count, number of rotations).
    map<int, vector<pair<int, int>>> cycle_data;
    cycle_data[4] = {{2, 11}, {4, 1}};                    // tetrahedron, |G| = 12
    cycle_data[6] = {{2, 8}, {3, 12}, {4, 3}, {6, 1}};    // cube, |G| = 24
    cycle_data[8] = {{2, 6}, {4, 17}, {8, 1}};            // octahedron, |G| = 24
    cycle_data[12] = {{4, 44}, {6, 15}, {12, 1}};         // dodecahedron, |G| = 60
    cycle_data[20] = {{4, 24}, {8, 20}, {10, 15}, {20, 1}};  // icosahedron, |G| = 60
    map<int, long long> group_size = {{4, 12}, {6, 24}, {8, 24}, {12, 60}, {20, 60}};

    // Stirling numbers of the second kind and factorials.
    vector<vector<long long>> stirling(MAX_S + 1, vector<long long>(MAX_S + 1, 0));
    stirling[0][0] = 1;
    for (int c = 1; c <= MAX_S; ++c) {
        for (int s = 1; s <= c; ++s) {
            stirling[c][s] = (stirling[c - 1][s - 1] + s * stirling[c - 1][s]) % MOD;
        }
    }
    vector<long long> factorial(MAX_S + 1, 1), inv_factorial(MAX_S + 1, 1);
    for (int i = 1; i <= MAX_S; ++i) factorial[i] = factorial[i - 1] * i % MOD;
    inv_factorial[MAX_S] = mod_pow(factorial[MAX_S], MOD - 2);
    for (int i = MAX_S; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % MOD;

    // w[t][s]: colorings of type t using exactly s given colors, up to rotation.
    vector<vector<long long>> w(F, vector<long long>(MAX_S + 1, 0));
    for (int t = 0; t < F; ++t) {
        long long inv_group = mod_pow(group_size[faces[t]], MOD - 2);
        for (int s = 1; s <= MAX_S; ++s) {
            long long sum = 0;
            for (auto &pr : cycle_data[faces[t]]) {
                int c = pr.first;
                long long count = pr.second;
                long long surjections = factorial[s] * stirling[c][s] % MOD;
                sum = (sum + count * surjections) % MOD;
            }
            w[t][s] = sum * inv_group % MOD;
        }
    }

    // choose_k[p][s] = C(K - p, s).
    vector<vector<long long>> choose_k(MAX_S + 1, vector<long long>(MAX_S + 1, 0));
    for (int p = 0; p <= MAX_S; ++p) {
        long long n = K - p;
        for (int s = 0; s <= MAX_S; ++s) {
            if (s == 0) {
                choose_k[p][s] = 1;
            } else if (n < s) {
                choose_k[p][s] = 0;
            } else {
                long long value = 1;
                for (int i = 0; i < s; ++i) value = value * ((n - i) % MOD) % MOD;
                choose_k[p][s] = value * inv_factorial[s] % MOD;
            }
        }
    }

    // Postorder traversal.
    vector<int> order;
    order.reserve(N);
    vector<int> stack;
    stack.push_back(1);
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        order.push_back(v);
        for (int u : children[v]) stack.push_back(u);
    }

    // A[v][p][tau]: subtree decorations where v avoids a parent of
    // type tau whose color set has size p.
    vector<vector<vector<long long>>> A(N + 1, vector<vector<long long>>(MAX_S + 1, vector<long long>(F, 0)));
    long long answer = 0;
    for (int idx = N - 1; idx >= 0; --idx) {
        int v = order[idx];
        // G[s][t] = product over children of A[child][s][t].
        vector<vector<long long>> G(MAX_S + 1, vector<long long>(F, 1));
        for (int u : children[v]) {
            for (int s = 0; s <= MAX_S; ++s) {
                for (int t = 0; t < F; ++t) {
                    G[s][t] = G[s][t] * A[u][s][t] % MOD;
                }
            }
        }
        // B[p][t]: v has type t and avoids a forbidden set of size p.
        vector<vector<long long>> B(MAX_S + 1, vector<long long>(F, 0));
        vector<long long> total_b(MAX_S + 1, 0);
        for (int p = 0; p <= MAX_S; ++p) {
            for (int t = 0; t < F; ++t) {
                long long sum = 0;
                for (int s = 0; s <= MAX_S; ++s) {
                    long long term = choose_k[p][s] * w[t][s] % MOD;
                    term = term * G[s][t] % MOD;
                    sum = (sum + term) % MOD;
                }
                B[p][t] = sum;
                total_b[p] = (total_b[p] + sum) % MOD;
            }
        }
        for (int p = 0; p <= MAX_S; ++p) {
            for (int tau = 0; tau < F; ++tau) {
                A[v][p][tau] = (total_b[p] - B[p][tau] + MOD) % MOD;
            }
        }
        if (v == 1) answer = total_b[0];
    }

    cout << answer % MOD << '\n';
    return 0;
}
