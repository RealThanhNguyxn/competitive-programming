#include <bits/stdc++.h>
using namespace std;

static const int MOD = 676767677;
static const int MAXF = 2000005; // enough for n + m up to 2e6

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

vector<long long> fact(MAXF), ifact(MAXF);

long long C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * ifact[k] % MOD * ifact[n - k] % MOD;
}

// Number of nonnegative K-tuples summing to (m-1)
long long ways(int K, int m) {
    // = C((m-1)+K-1, K-1) = C(m+K-2, K-1)
    return C(m + K - 2, K - 1);
}

int n, m;
long long answer;

void dfs(int l, int r, int depth) {
    if (l > r) return;

    int mid = (l + r) >> 1;

    // 1-indexed interpretation:
    // left boundary checked position is l-1, right boundary checked position is r+1
    int leftLen = mid - l + 1;     // variables forced to 0 if a[l-1] = a[mid]
    int rightLen = r - mid + 1;    // variables forced to 0 if a[mid] = a[r+1]
    int bothLen = r - l + 2;       // variables forced to 0 if both equalities hold

    long long cnt = ways(n + 1, m); // all good arrays

    if (l > 1) cnt = (cnt - ways(n + 1 - leftLen, m) + MOD) % MOD;
    if (r < n) cnt = (cnt - ways(n + 1 - rightLen, m) + MOD) % MOD;
    if (l > 1 && r < n) cnt = (cnt + ways(n + 1 - bothLen, m)) % MOD;

    answer = (answer + cnt * depth) % MOD;

    dfs(l, mid - 1, depth + 1);
    dfs(mid + 1, r, depth + 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for (int i = 1; i < MAXF; ++i) fact[i] = fact[i - 1] * i % MOD;
    ifact[MAXF - 1] = modpow(fact[MAXF - 1], MOD - 2);
    for (int i = MAXF - 2; i >= 0; --i) ifact[i] = ifact[i + 1] * (i + 1) % MOD;

    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        answer = 0;
        dfs(1, n, 1);
        cout << answer % MOD << '\n';
    }
    return 0;
}