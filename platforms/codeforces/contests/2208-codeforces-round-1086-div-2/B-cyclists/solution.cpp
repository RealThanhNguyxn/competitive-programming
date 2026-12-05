#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k, p, m;
        cin >> n >> k >> p >> m;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];

        long long A = 0, B = 0;

        // A = sum of smallest (p-k) costs among cards before p
        if (p > k) {
            vector<int> pref;
            for (int i = 1; i < p; i++) pref.push_back(a[i]);
            sort(pref.begin(), pref.end());
            for (int i = 0; i < p - k; i++) A += pref[i];
        }

        // B = sum of smallest (n-k) costs among all cards except a[p]
        if (n > k) {
            vector<int> other;
            for (int i = 1; i <= n; i++) {
                if (i != p) other.push_back(a[i]);
            }
            sort(other.begin(), other.end());
            for (int i = 0; i < n - k; i++) B += other[i];
        }

        long long first = A + a[p];
        long long cycle = B + a[p];

        if (m < first) {
            cout << 0 << '\n';
        } else {
            cout << 1 + (m - first) / cycle << '\n';
        }
    }
    return 0;
}