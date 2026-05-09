#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];

        vector<long long> cnt(n + 2, 0), f(n + 2, 0);
        for (int i = 1; i <= n; i++) cnt[a[i]]++;
        for (int h = n; h >= 1; h--) f[h] = f[h + 1] + cnt[h];

        long long base = 0;
        for (int i = 1; i <= n; i++) base += (long long)(n - i) * a[i];
        for (int h = 1; h <= n; h++) base -= f[h] * (f[h] - 1) / 2;

        long long best = 0;
        for (int k = 1; k <= n; k++) {
            long long gain = (long long)k + f[a[k]] - n - 1;
            if (gain > best) best = gain;
        }
        cout << base + best << '\n';
    }
    return 0;
}
