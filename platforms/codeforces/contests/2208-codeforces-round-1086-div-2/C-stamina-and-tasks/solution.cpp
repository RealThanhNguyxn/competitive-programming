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

        vector<long double> c(n + 1), p(n + 1);
        for (int i = 1; i <= n; ++i) {
            int ci, pi;
            cin >> ci >> pi;
            c[i] = ci;
            p[i] = pi / 100.0L;
        }

        long double ans = 0.0L; // this is f[i+1] while iterating backwards
        for (int i = n; i >= 1; --i) {
            ans = max(ans, c[i] + (1.0L - p[i]) * ans);
        }

        cout << fixed << setprecision(10) << (double)ans << '\n';
    }
    return 0;
}