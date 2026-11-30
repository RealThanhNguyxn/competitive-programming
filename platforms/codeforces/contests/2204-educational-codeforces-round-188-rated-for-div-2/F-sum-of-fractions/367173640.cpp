#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353;

long long mod_pow(long long a, long long e) {
    long long r = 1 % MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<long long> k(m);
    for (int i = 0; i < m; ++i) cin >> k[i];

    // -------- Part A: base sum --------
    long long base = 0;
    for (int i = 1; i <= n; ++i) {
        long long inv = mod_pow(a[i], MOD - 2);
        long long cnt = 1LL * i * (n - i + 1) % MOD;
        base = (base + cnt * inv) % MOD;
    }

    // -------- Part B1: count subarrays by minimum value --------
    vector<int> prevLess(n + 1), nextLessEq(n + 1);
    vector<int> st;

    // prev strictly less
    st.clear();
    for (int i = 1; i <= n; ++i) {
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        prevLess[i] = st.empty() ? 0 : st.back();
        st.push_back(i);
    }

    // next less or equal
    st.clear();
    for (int i = n; i >= 1; --i) {
        while (!st.empty() && a[st.back()] > a[i]) st.pop_back();
        nextLessEq[i] = st.empty() ? n + 1 : st.back();
        st.push_back(i);
    }

    vector<pair<int, long long>> raw;
    raw.reserve(n);
    for (int i = 1; i <= n; ++i) {
        long long ways = 1LL * (i - prevLess[i]) * (nextLessEq[i] - i);
        raw.push_back({a[i], ways});
    }

    sort(raw.begin(), raw.end());

    struct Item {
        int x;
        long long cnt_raw;  // real count, fits in int64
    };

    vector<Item> items;
    for (auto &p : raw) {
        if (items.empty() || items.back().x != p.first) {
            items.push_back({p.first, p.second});
        } else {
            items.back().cnt_raw += p.second;
        }
    }

    // Precompute total T = sum C_x / x
    long long totalInv = 0;
    for (auto &it : items) {
        long long invx = mod_pow(it.x, MOD - 2);
        totalInv = (totalInv + (it.cnt_raw % MOD) * invx) % MOD;
    }

    // -------- Sweep queries --------
    long long activeCnt = 0;   // A = sum C_x
    long long activeX = 0;     // B = sum C_x * x
    long long activeInv = 0;   // D = sum C_x / x

    int ptr = 0;
    for (int qi = 0; qi < m; ++qi) {
        while (ptr < (int)items.size() && 1LL * items[ptr].x <= k[qi] + 1) {
            long long cnt = items[ptr].cnt_raw % MOD;
            long long x = items[ptr].x;
            long long invx = mod_pow(x, MOD - 2);

            activeCnt = (activeCnt + cnt) % MOD;
            activeX = (activeX + cnt * (x % MOD)) % MOD;
            activeInv = (activeInv + cnt * invx) % MOD;
            ++ptr;
        }

        long long kk = k[qi] % MOD;

        long long extra = 0;
        extra = (extra + kk * totalInv) % MOD;
        extra = (extra + (kk + 2) % MOD * activeCnt) % MOD;
        extra = (extra - activeX + MOD) % MOD;
        extra = (extra - ((kk + 1) % MOD) * activeInv % MOD + MOD) % MOD;

        long long ans = (base + extra) % MOD;
        cout << ans << '\n';
    }

    return 0;
}