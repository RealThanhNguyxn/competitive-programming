#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long k;
        cin >> n >> k;

        if (k < n || k > 2LL * n - 1) {
            cout << "NO\n";
            continue;
        }

        long long m = k - n;       // mismatches we need
        int s = (int)m + 1;        // size of "max" block

        vector<int> a;
        a.reserve(2 * n);

        // max block on numbers 1..s: [1,2,1,3,2,...,s,s-1,s]
        a.push_back(1);
        for (int i = 2; i <= s; ++i) {
            a.push_back(i);
            a.push_back(i - 1);
        }
        a.push_back(s);

        // remaining numbers as adjacent pairs
        for (int x = s + 1; x <= n; ++x) {
            a.push_back(x);
            a.push_back(x);
        }

        cout << "YES\n";
        for (int i = 0; i < 2 * n; ++i) {
            if (i) cout << ' ';
            cout << a[i];
        }
        cout << '\n';
    }
    return 0;
}