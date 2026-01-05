#include <bits/stdc++.h>
using namespace std;

static long long ipow_ll(long long a, int e, long long limit) {
    long long r = 1;
    for (int i = 0; i < e; i++) {
        if (a != 0 && r > limit / a) return limit + 1; // overflow/too big
        r *= a;
        if (r > limit) return limit + 1;
    }
    return r;
}

long long dfs(int rem, int idx, const vector<int>& pows) {
    if (rem == 0) return 1;
    if (rem < 0) return 0;
    if (idx >= (int)pows.size()) return 0;

    if (pows[idx] > rem) return 0;

    long long ways = 0;
    ways += dfs(rem - pows[idx], idx + 1, pows);
    ways += dfs(rem, idx + 1, pows);
    return ways;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int X, N;
    cin >> X >> N;

    vector<int> pows;
    for (int i = 1;; i++) {
        long long v = ipow_ll(i, N, X);
        if (v > X) break;
        pows.push_back((int)v);
    }

    cout << dfs(X, 0, pows) << "\n";
    return 0;
}
