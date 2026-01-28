#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx = 0, size = 0;
    char buf[BUFSIZE];

    inline char read() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    inline int nextInt() {
        char c;
        do { c = read(); } while (c <= ' ' && c);
        int sign = 1;
        if (c == '-') { sign = -1; c = read(); }
        int x = 0;
        while (c > ' ') {
            x = x * 10 + (c - '0');
            c = read();
        }
        return x * sign;
    }
};

static vector<int> A, B, lg2v;
static vector<vector<int>> stMaxA, stMinB;

inline int getMaxA(int l, int r) {
    int k = lg2v[r - l + 1];
    return max(stMaxA[k][l], stMaxA[k][r - (1 << k) + 1]);
}
inline int getMinB(int l, int r) {
    int k = lg2v[r - l + 1];
    return min(stMinB[k][l], stMinB[k][r - (1 << k) + 1]);
}
inline long long diffLR(int l, int r) {
    return (long long)getMaxA(l, r) - (long long)getMinB(l, r);
}

long long solve(int L, int R) {
    if (L == R) return (A[L] == B[L]) ? 1LL : 0LL;

    int mid = (L + R) >> 1;
    long long ans = solve(L, mid) + solve(mid + 1, R);

    int leftLen = mid - L + 1;
    int rightLen = R - mid;

    if (leftLen <= rightLen) {
        // iterate i on left, binary search j on right
        for (int i = mid; i >= L; --i) {
            int lo = mid + 1, hi = R + 1;
            while (lo < hi) {
                int m = (lo + hi) >> 1;
                if (diffLR(i, m) >= 0) hi = m;
                else lo = m + 1;
            }
            int p1 = lo;

            lo = mid + 1; hi = R + 1;
            while (lo < hi) {
                int m = (lo + hi) >> 1;
                if (diffLR(i, m) > 0) hi = m;
                else lo = m + 1;
            }
            int p2 = lo;

            if (p1 <= R && diffLR(i, p1) == 0) ans += (p2 - p1);
        }
    } else {
        // iterate j on right, binary search i on left (diff is non-increasing as i increases)
        for (int j = mid + 1; j <= R; ++j) {
            int lo = L, hi = mid + 1;
            while (lo < hi) {
                int m = (lo + hi) >> 1;
                if (diffLR(m, j) <= 0) hi = m;
                else lo = m + 1;
            }
            int p1 = lo;

            lo = L; hi = mid + 1;
            while (lo < hi) {
                int m = (lo + hi) >> 1;
                if (diffLR(m, j) < 0) hi = m;
                else lo = m + 1;
            }
            int p2 = lo;

            if (p1 <= mid && diffLR(p1, j) == 0) ans += (p2 - p1);
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FastScanner fs;
    int n = fs.nextInt();
    A.resize(n);
    B.resize(n);
    for (int i = 0; i < n; i++) A[i] = fs.nextInt();
    for (int i = 0; i < n; i++) B[i] = fs.nextInt();

    lg2v.assign(n + 1, 0);
    for (int i = 2; i <= n; i++) lg2v[i] = lg2v[i >> 1] + 1;

    int K = lg2v[n] + 1;
    stMaxA.assign(K, vector<int>(n));
    stMinB.assign(K, vector<int>(n));

    for (int i = 0; i < n; i++) {
        stMaxA[0][i] = A[i];
        stMinB[0][i] = B[i];
    }

    for (int k = 1; k < K; k++) {
        int span = 1 << (k - 1);
        int limit = n - (1 << k) + 1;
        for (int i = 0; i < limit; i++) {
            stMaxA[k][i] = max(stMaxA[k - 1][i], stMaxA[k - 1][i + span]);
            stMinB[k][i] = min(stMinB[k - 1][i], stMinB[k - 1][i + span]);
        }
    }

    cout << solve(0, n - 1) << "\n";
    return 0;
}
