#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    long long sumAbs = 0;
    long long g = 0;

    for (int i = 0; i + 1 < n; ++i) {
        long long d = llabs(a[i + 1] - a[i]);
        sumAbs += d;
        g = std::gcd(g, 2LL * d);
    }

    if (g == 0) {
        cout << a.back() << '\n';
        return 0;
    }

    long long r = a[0] % g;
    long long minA1 = (r == 0 ? g : r);

    cout << minA1 + sumAbs << '\n';
    return 0;
}