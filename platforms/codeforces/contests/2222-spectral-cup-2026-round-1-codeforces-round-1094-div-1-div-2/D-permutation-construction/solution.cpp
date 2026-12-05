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

        vector<long long> a(n + 1);
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }

        vector<long long> pref(n + 1);
        pref[1] = 0;

        for (int i = 2; i <= n; i++) {
            pref[i] = pref[i - 1] + a[i - 1];
        }

        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 1);

        sort(idx.begin(), idx.end(), [&](int x, int y) {
            if (pref[x] != pref[y]) return pref[x] > pref[y];
            return x < y;
        });

        vector<int> p(n + 1);

        for (int value = 1; value <= n; value++) {
            p[idx[value - 1]] = value;
        }

        for (int i = 1; i <= n; i++) {
            cout << p[i] << " ";
        }
        cout << '\n';
    }

    return 0;
}