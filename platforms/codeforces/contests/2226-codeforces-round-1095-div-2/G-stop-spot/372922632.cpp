#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

const int64 MOD = 998244353;
const int MAXN = 1000000 + 5;

struct CustomHash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

int64 fact[MAXN];

int64 mod_pow(int64 a, int64 e) {
    a %= MOD;
    int64 res = 1;

    while (e > 0) {
        if (e & 1) res = res * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }

    return res;
}

vector<int> manacher_even(const vector<int>& a) {
    int n = (int)a.size();
    vector<int> d2(n);

    int l = 0, r = -1;

    for (int i = 0; i < n; i++) {
        int k = (i > r ? 0 : min(d2[l + r - i + 1], r - i + 1));

        while (i + k < n && i - k - 1 >= 0 &&
               a[i + k] == a[i - k - 1]) {
            k++;
        }

        d2[i] = k;

        if (i + k - 1 > r) {
            l = i - k;
            r = i + k - 1;
        }
    }

    return d2;
}

struct Node {
    int64 cnt = 0;
    int head = -1;
    int deg = 0;
};

struct Edge {
    int to;
    int next;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    int T;
    cin >> T;

    while (T--) {
        int n, m;
        cin >> n >> m;

        vector<int> a(n);
        for (int& x : a) cin >> x;

        vector<int> d2 = manacher_even(a);

        int64 base = 0;
        for (int x : d2) base += x;

        vector<int> nxt(n), last(m + 1, n);

        for (int i = n - 1; i >= 0; i--) {
            nxt[i] = last[a[i]];
            last[a[i]] = i;
        }

        vector<Node> trie;
        vector<Edge> edges;

        trie.reserve(2 * n + 5);
        edges.reserve(2 * n + 5);

        trie.push_back(Node{});

        unordered_map<uint64_t, int, CustomHash> go;
        go.reserve(2 * n + 5);
        go.max_load_factor(0.7);

        auto get_child = [&](int u, int c) -> int {
            // c <= 1e6 < 2^20, so this packing is collision-free.
            uint64_t key = (uint64_t(u) << 20) | uint64_t(c);

            auto it = go.find(key);
            if (it != go.end()) return it->second;

            int v = (int)trie.size();
            trie.push_back(Node{});

            edges.push_back({v, trie[u].head});
            trie[u].head = (int)edges.size() - 1;
            trie[u].deg++;

            go[key] = v;
            return v;
        };

        auto add_distinct_suffix_ending_at = [&](int r) {
            int u = 0;

            for (int j = r; j >= 0 && nxt[j] > r; j--) {
                u = get_child(u, a[j]);
                trie[u].cnt++;
            }
        };

        // Positive even palindromic suffix R.
        for (int center = 1; center < n; center++) {
            int need = n - center;

            if (d2[center] >= need) {
                int r = 2 * center - n - 1;

                if (r >= 0) {
                    add_distinct_suffix_ending_at(r);
                }
            }
        }

        // Empty R: palindrome is S + reverse(S), centered at the boundary.
        add_distinct_suffix_ending_at(n - 1);

        unordered_map<uint64_t, int64, CustomHash> ways;
        ways.reserve(2 * trie.size() + 5);
        ways.max_load_factor(0.7);

        struct State {
            int u;
            int depth;
            int64 extra;
        };

        vector<State> st;
        st.reserve(trie.size());
        st.push_back({0, 0, 0});

        while (!st.empty()) {
            State cur = st.back();
            st.pop_back();

            int u = cur.u;
            int rem = m - cur.depth;

            if (rem == 0) {
                int64& w = ways[(uint64_t)cur.extra];
                w++;
                if (w == MOD) w = 0;
                continue;
            }

            int empty_choices = rem - trie[u].deg;

            if (empty_choices > 0) {
                int64 add = (int64)empty_choices * fact[rem - 1] % MOD;
                int64& w = ways[(uint64_t)cur.extra];

                w += add;
                if (w >= MOD) w -= MOD;
            }

            for (int e = trie[u].head; e != -1; e = edges[e].next) {
                int v = edges[e].to;
                st.push_back({
                    v,
                    cur.depth + 1,
                    cur.extra + trie[v].cnt
                });
            }
        }

        int64 ans = 0;

        for (auto [x_unsigned, cnt] : ways) {
            int64 x = (int64)x_unsigned;
            ans += mod_pow(cnt, base + x + 1);
            if (ans >= MOD) ans -= MOD;
        }

        cout << ans << '\n';
    }

    return 0;
}