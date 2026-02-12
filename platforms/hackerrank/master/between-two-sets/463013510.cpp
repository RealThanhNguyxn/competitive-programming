#include <bits/stdc++.h>
using namespace std;

static long long lcm_ll(long long a, long long b) {
    return a / std::gcd(a, b) * b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> a(n), b(m);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> b[i];

    long long L = a[0];
    for (int i = 1; i < n; i++) L = lcm_ll(L, a[i]);

    long long G = b[0];
    for (int i = 1; i < m; i++) G = std::gcd(G, b[i]);

    int ans = 0;
    for (long long x = L; x <= G; x += L) {
        if (G % x == 0) ans++;
    }

    cout << ans;
    return 0;
}
