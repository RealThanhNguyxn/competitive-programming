#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

i128 bgcd(i128 a, i128 b) {
    while (b != 0) {
        i128 r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    i128 L = 1;
    for (int d = 2; d <= 51; d++) {
        L = L / bgcd(L, (i128)d) * d;
    }

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<int> y(n);
        for (int i = 0; i < n; i++) cin >> y[i];
        vector<int> sorted = y;
        sort(sorted.begin(), sorted.end());

        i128 sum = 0;
        for (int h : y) {
            int first = lower_bound(sorted.begin(), sorted.end(), h) - sorted.begin();
            int m = n - first;
            sum += L / (m + 1);
        }
        i128 numerator = (i128)(n + 1) * sum;
        i128 cents = (200 * numerator + L) / (2 * L);

        long long whole = (long long)(cents / 100);
        long long frac = (long long)(cents % 100);
        cout << whole << "." << setw(2) << setfill('0') << frac << "\n";
        cout << setfill(' ');
    }
    return 0;
}
