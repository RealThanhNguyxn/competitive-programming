#include <bits/stdc++.h>
using namespace std;

const int N = 2000000, DB = 20;
int n, a[N + 1];
int ansv[N + 1];
int mid;

inline void op(int x, int y) {
    if (x > y) swap(x, y);
    ansv[y - x] = x;
    a[x] ^= 1;
    a[y] ^= 1;
}

inline void del(int x, int y) {
    if (x > y) swap(x, y);
    if (!ansv[y - x]) return;
    ansv[y - x] = 0;
    a[x] ^= 1;
    a[y] ^= 1;
}

namespace DP {
    int n;
    static bool f[DB + 1][1 << (DB + 1)];
    static int g[DB + 1][1 << (DB + 1)];

    void dp() {
        n = DB;
        f[n][0] = 1;
        for (int S = 1; S < (1 << n); S <<= 1) f[n][S] = 1;
        for (int len = n; len >= 2; len -= 2) {
            for (int S = 0; S < (1 << n); S++) {
                if (!f[len][S]) continue;
                f[len - 2][S] = 1;
                g[len - 2][S] = -1;
                for (int i = 0; i + len - 1 < n; i++) {
                    int T = S ^ (1 << i) ^ (1 << (i + len - 1));
                    f[len - 2][T] = 1;
                    g[len - 2][T] = i;
                }
            }
        }
    }

    vector<int> ask(int S) {
        int len = 0;
        vector<int> res(n + 2);
        while (len < n) {
            int pos = g[len][S];
            res[len + 1] = pos;
            if (pos != -1) {
                S ^= 1 << pos;
                S ^= 1 << (pos + len + 1);
            }
            len += 2;
        }
        return res;
    }
}

int solvec(int l, int r, int p) {
    if (!l) return p;
    if (a[l] == a[r]) {
        if (a[l]) op(l, r);
        return solvec(l - 1, r + 1, p);
    }
    if (p) op(p, p + r - l);
    if (a[l]) return solvec(l - 1, r + 1, l);
    else return solvec(l - 1, r + 1, r);
}

void solvep(int l, int r, int p, bool flag) {
    if (l >= r) return;
    if (!p) {
        if (a[l] == a[r]) {
            if (a[l]) op(l, r);
            solvep(l + 1, r - 1, 0, 0);
            return;
        }
        if (a[l]) solvep(l + 1, r - 1, l, 0);
        else solvep(l + 1, r - 1, r, 0);
        return;
    }
    if (r - l + 1 == DB) {
        int S = 0;
        for (int i = l; i <= r; ++i) S |= a[i] << (i - l);
        vector<int> res = DP::ask(S);
        for (int len = r - l; len >= 1; len -= 2) {
            if (res[len] != -1) op(res[len] + l, res[len] + len + l);
        }
        return;
    }

    int x = l + r - p, y = p;
    if (x > y) swap(x, y);
    int A = l - x, B = r - l + 1;
    int len = y - x - 2;

    auto f = [&](int aa) {
        int bb = aa + len;
        len -= 2;
        aa = aa + x;
        bb = bb + x;
        if (p > l) {
            aa = l + r - aa;
            bb = l + r - bb;
        }
        op(aa, bb);
    };

    if (!flag && r - l + 1 >= 10 && abs(A - B) == 1) {
        for (int i = x + 1; i < l; ++i) del(i, l + r - i);
        int type = a[l] | (a[r] << 1);
        if (p > r) type = a[r] | (a[l] << 1);

        if (A == B - 1) {
            switch (type) {
                case 0: for (int i = 0; i <= B - 4; i++) f(i); f(2 * B - 5); f(B - 3); break;
                case 1: f(0); for (int i = 3; i <= B - 3; i += 2) f(i), f(i - 1); f(B - 1); f(1); break;
                case 2: for (int i = 0; i <= B - 3; i++) f(i); f(2 * B - 3); break;
                case 3: for (int i = 1; i <= B - 2; i++) f(i); f(0); break;
            }
        } else if (A == B) {
            switch (type) {
                case 0: for (int i = 0; i <= B - 2; i++) f(i); f(2 * B - 1); break;
                case 1:
                    if (B % 3 == 2) { f(1); f(0); for (int i = 3; i <= B - 5; i += 3) f(i + 1), f(i + 2), f(i); f(B - 1); f(B); f(2); }
                    else if (B % 3 == 0) { f(1); f(0); for (int i = 3; i <= B - 6; i += 3) f(i + 1), f(i + 2), f(i); f(B - 3); f(B); f(B - 1); f(2); }
                    else { f(1); f(0); for (int i = 3; i <= B - 7; i += 3) f(i + 1), f(i + 2), f(i); f(B - 3); f(B - 4); f(B); f(B - 1); f(2); }
                    break;
                case 2: f(1); f(0); for (int i = 3; i <= B - 3; i += 2) f(i), f(i - 1); f(B - 1); f(2 * B - 2); break;
                case 3: f(0); for (int i = 3; i <= B - 1; i += 2) f(i), f(i - 1); f(1); break;
            }
        } else if (A == B + 1) {
            switch (type) {
                case 0: for (int i = 1; i <= B; i++) f(i); f(0); break;
                case 1: for (int i = 1; i < B; i++) f(i); f(0); f(B); break;
                case 2: for (int i = 1; i <= B - 1; i += 2) f(i), f(i - 1); f(2 * B); break;
                case 3:
                    if (B % 3 == 2) { f(0); f(1); for (int i = 3; i <= B - 2; i += 3) f(i + 2), f(i), f(i + 1); f(2); }
                    else if (B % 3 == 0) { f(1); f(0); for (int i = 3; i <= B - 3; i += 3) f(i + 1), f(i + 2), f(i); f(B); f(2); }
                    else { f(1); f(0); for (int i = 4; i <= B - 3; i += 3) f(i), f(i + 1), f(i - 1); f(B); f(B - 1); f(2); }
                    break;
            }
        }

        for (int i = x; i <= l; ++i) if (a[i]) { solvep(l + 1, r - 1, i, 1); return; }
        for (int i = r; i <= y; ++i) if (a[i]) { solvep(l + 1, r - 1, i, 1); return; }
        solvep(l + 1, r - 1, 0, 1);
        return;
    }

    if (a[l] && a[r]) {
        op(l, r);
        solvep(l + 1, r - 1, p, flag);
        return;
    }

    len = r - l;
    auto down = [&]() {
        if (a[l]) solvep(l + 1, r - 1, l, 0);
        else if (a[r]) solvep(l + 1, r - 1, r, 0);
        else solvep(l + 1, r - 1, 0, 0);
    };

    if (p + len > l && p + len < r) { op(p, p + len); down(); return; }
    if (p - len > l && p - len < r) { op(p, p - len); down(); return; }
    down();
}

int rn;

void solve_one() {
    cin >> n;
    rn = (n >> 1);
    for (int i = 1; i <= n; ++i) {
        char ch; cin >> ch;
        a[i] = ch - '0';
    }
    for (int i = 1; i <= n; ++i) ansv[i] = 0;

    if (!(n & 1)) {
        op(n - (n >> 1), n);
        --n;
    }

    mid = ((n + 1) >> 1);
    if (!(mid & 1)) --mid;

    int p = solvec((mid >> 1), (mid >> 1) + 2, (a[(mid >> 1) + 1] ? (mid >> 1) + 1 : 0));
    (void)p;
    solvep(mid + 1, n, 0, 0);

    for (int i = 1; i <= rn; ++i) cout << ansv[i] << ' ';
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    DP::dp();
    int T;
    cin >> T;
    while (T--) solve_one();
    return 0;
}
