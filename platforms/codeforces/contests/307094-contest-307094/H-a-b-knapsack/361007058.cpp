#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx = 0, size = 0;
    unsigned char buf[BUFSIZE];

    inline int read() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return EOF;
        }
        return buf[idx++];
    }

    template <class T>
    bool readInt(T &out) {
        int c = read();
        while (c <= ' ' && c != EOF) c = read();
        if (c == EOF) return false;

        long long sign = 1;
        if (c == '-') { sign = -1; c = read(); }

        long long val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = read();
        }
        out = (T)(val * sign);
        return true;
    }
};

int main() {
    FastScanner fs;
    int n, m;
    long long s, A, B;
    fs.readInt(n); fs.readInt(m); fs.readInt(s); fs.readInt(A); fs.readInt(B);

    vector<long long> a(n), b(m);
    for (int i = 0; i < n; ++i) fs.readInt(a[i]);
    for (int i = 0; i < m; ++i) fs.readInt(b[i]);

    sort(a.begin(), a.end(), greater<long long>());
    sort(b.begin(), b.end(), greater<long long>());

    vector<long long> prefA(n + 1, 0), prefB(m + 1, 0);
    for (int i = 1; i <= n; ++i) prefA[i] = prefA[i - 1] + a[i - 1];
    for (int i = 1; i <= m; ++i) prefB[i] = prefB[i - 1] + b[i - 1];

    long long maxA = (A == 0 ? 0 : min<long long>(n, s / A));
    long long ans = 0;

    for (long long i = 0; i <= maxA; ++i) {
        long long rem = s - i * A;
        long long j = min<long long>(m, rem / B);
        ans = max(ans, prefA[(int)i] + prefB[(int)j]);
    }

    cout << ans << "\n";
    return 0;
}
