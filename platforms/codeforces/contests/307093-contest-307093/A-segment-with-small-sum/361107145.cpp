#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long s;
    cin >> n >> s;

    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    long long cur = 0;
    int l = 0;
    int best = 0;

    for (int r = 0; r < n; r++) {
        cur += a[r];
        while (l <= r && cur > s) {
            cur -= a[l];
            l++;
        }
        if (cur <= s) best = max(best, r - l + 1);
    }

    cout << best << "\n";
    return 0;
}
