#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int MAXN = 200000 + 5;

long long modpow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = (r * a) % MOD;
        a = (a * a) % MOD;
        e >>= 1;
    }
    return r;
}

long long fact[MAXN], invfact[MAXN];

long long C(int n, int k) {
    if (n < 0 || k < 0 || k > n) return 0;
    return fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
}

long long solve_case(vector<int> p) {
    int n = (int)p.size();
    int pos1 = -1, posn = -1;
    for (int i = 0; i < n; i++) {
        if (p[i] == 1) pos1 = i;
        if (p[i] == n) posn = i;
    }

    if (pos1 > posn) {
        reverse(p.begin(), p.end());
        pos1 = n - 1 - pos1;
        posn = n - 1 - posn;
    }

    vector<vector<int>> g(n);

    if ((pos1 % 2) == (posn % 2)) {
        for (int i = ((pos1 & 1) ^ 1); i < n; i += 2) {
            if (i >= 2) g[i - 2].push_back(i);
        }
        for (int i = pos1 - 2; i >= 0; i -= 2) {
            g[i + 2].push_back(i);
        }
        for (int i = pos1 + 2; i <= posn; i += 2) {
            g[i - 2].push_back(i);
        }
        for (int i = posn + 2; i < n; i += 2) {
            g[i].push_back(i - 2);
        }
    } else {
        for (int i = pos1 - 2; i >= 0; i -= 2) {
            g[i + 2].push_back(i);
        }
        for (int i = pos1 + 2; i < n; i += 2) {
            g[i - 2].push_back(i);
        }
        for (int i = posn - 2; i >= 0; i -= 2) {
            g[i].push_back(i + 2);
        }
        for (int i = posn + 2; i < n; i += 2) {
            g[i].push_back(i - 2);
        }
    }

    if (pos1 != 0) {
        if (pos1 % 2 == 0) g[0].push_back(1);
        else g[1].push_back(0);
    }
    if (posn != 0) {
        if (posn % 2 == (n - 1) % 2) g[n - 2].push_back(n - 1);
        else g[n - 1].push_back(n - 2);
    }

    g[pos1].clear();

    for (int i = 0; i < n; i++) {
        if (i == pos1 || i == posn) continue;
        if ((int)g[i].size() != 1) return 0;
        if (g[i][0] == posn) g[i].clear();
    }

    vector<int> indeg(n, 0);
    for (int v = 0; v < n; v++) {
        for (int to : g[v]) indeg[to]++;
    }

    vector<pair<int,int>> pos(n + 1, {0, 0});
    int t = 0, cnt = 0;

    for (int i = 0; i < n; i++) {
        if (i == pos1 || i == posn || indeg[i] > 0) continue;

        t++;
        cnt = 0;
        if (t == 1) {
            pos[1] = {t, cnt};
            cnt++;
        }

        int j = i;
        while (true) {
            int val = p[j];
            if (val != 0) pos[val] = {t, cnt};
            cnt++;

            if (g[j].empty()) break;
            j = g[j][0];
        }
    }

    pos[n] = {t, cnt};

    long long ans = 1;
    int i = 1;
    while (i < n) {
        int j = i + 1;
        while (j <= n && pos[j].first == 0) j++;

        int ti = pos[i].first;
        int ci = pos[i].second + 1;          // cA(i)
        if (ti == 2) ci = i - ci;

        int tj = pos[j].first;
        int cj = pos[j].second;              // cA(j-1)
        if (tj == 2) cj = (j - 1) - cj;

        ans = ans * C(j - i - 1, cj - ci) % MOD;
        i = j;
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[MAXN - 1] = modpow(fact[MAXN - 1], MOD - 2);
    for (int i = MAXN - 1; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        cout << solve_case(a) << "\n";
    }
    return 0;
}
