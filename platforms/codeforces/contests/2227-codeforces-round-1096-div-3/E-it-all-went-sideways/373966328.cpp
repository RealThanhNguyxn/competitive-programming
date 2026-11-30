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
        vector<int> a(n + 1), s(n + 2, INT_MAX), cnt(n + 2, 0);
        long long sumA = 0, sumS = 0;
        for (int i = 1; i <= n; i++) { cin >> a[i]; sumA += a[i]; }
        for (int i = n; i >= 1; i--) s[i] = min(a[i], s[i + 1]);
        for (int i = 1; i <= n; i++) sumS += s[i];

        long long base = sumA - sumS;
        long long best = 0;
        for (int k = 1; k <= n; k++) {
            cnt[s[k]]++;
            long long gain = (long long)cnt[a[k]] - 1;
            if (gain > best) best = gain;
        }
        cout << base + best << '\n';
    }
    return 0;
}
