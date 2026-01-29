#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        vector<long long> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        vector<long long> b(n);
        for (int i = 0; i < n; i++) cin >> b[i];

        sort(a.begin(), a.end(), greater<long long>());

        long long ans = 0;

        long long m = 0;       // usable swords count
        long long sum = 0;     // sum of b[0..h-1]
        int h = 0;             // levels completed

        for (int i = 0; i < n; ) {
            long long x = a[i];
            int j = i;
            while (j < n && a[j] == x) j++;

            m += (j - i);

            while (h < n && sum + b[h] <= m) {
                sum += b[h];
                h++;
            }

            ans = max(ans, x * 1LL * h);
            i = j;
        }

        cout << ans << "\n";
    }
    return 0;
}
