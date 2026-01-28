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

    inline long long nextLongLong() {
        char c;
        do { c = read(); } while (c <= ' ' && c);
        long long sign = 1;
        if (c == '-') { sign = -1; c = read(); }
        long long x = 0;
        while (c > ' ') {
            x = x * 10 + (c - '0');
            c = read();
        }
        return x * sign;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FastScanner fs;
    int n = (int)fs.nextLongLong();
    long long s = fs.nextLongLong();
    int l = (int)fs.nextLongLong();

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) a[i] = fs.nextLongLong();

    const long long INF = (long long)4e18;
    vector<long long> dp(n + 1, INF);
    dp[0] = 0;

    deque<int> dqMax, dqMin;
    int L = 1;

    multiset<pair<long long,int>> ms;
    int removePtr = 0;

    for (int i = 1; i <= n; i++) {
        while (!dqMax.empty() && a[dqMax.back()] <= a[i]) dqMax.pop_back();
        dqMax.push_back(i);
        while (!dqMin.empty() && a[dqMin.back()] >= a[i]) dqMin.pop_back();
        dqMin.push_back(i);

        while (!dqMax.empty() && !dqMin.empty() && a[dqMax.front()] - a[dqMin.front()] > s) {
            if (dqMax.front() == L) dqMax.pop_front();
            if (dqMin.front() == L) dqMin.pop_front();
            L++;
        }

        if (i - l >= 0) {
            int j = i - l;
            ms.insert({dp[j], j});
        }

        int targetLeft = L - 1;
        while (removePtr < targetLeft && removePtr <= i - l) {
            auto it = ms.find({dp[removePtr], removePtr});
            if (it != ms.end()) ms.erase(it);
            removePtr++;
        }

        if (!ms.empty()) {
            long long best = ms.begin()->first;
            if (best < INF / 2) dp[i] = best + 1;
        }
    }

    if (dp[n] >= INF / 2) cout << -1 << "\n";
    else cout << dp[n] << "\n";

    return 0;
}
