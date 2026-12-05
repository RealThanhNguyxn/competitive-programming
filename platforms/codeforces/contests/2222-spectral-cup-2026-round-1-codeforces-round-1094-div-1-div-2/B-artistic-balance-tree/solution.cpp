#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n, m;
        cin >> n >> m;

        vector<long long> odd, even;
        long long total = 0;

        for (int i = 1; i <= n; i++) {
            long long x;
            cin >> x;
            total += x;

            if (i % 2 == 1) odd.push_back(x);
            else even.push_back(x);
        }

        int needOdd = 0, needEven = 0;

        for (int i = 0; i < m; i++) {
            int x;
            cin >> x;

            if (x % 2 == 1) needOdd++;
            else needEven++;
        }

        auto best_marked = [&](vector<long long> v, int k) -> long long {
            if (k == 0) return 0;

            sort(v.rbegin(), v.rend());

            long long res = 0;
            bool took = false;

            for (int i = 0; i < min(k, (int)v.size()); i++) {
                if (v[i] > 0) {
                    res += v[i];
                    took = true;
                }
            }

            // If this parity appears in x, at least one element of this parity
            // must be marked. If no positive value was worth marking, mark the largest.
            if (!took) {
                res = v[0];
            }

            return res;
        };

        long long marked = best_marked(odd, needOdd) + best_marked(even, needEven);

        cout << total - marked << '\n';
    }

    return 0;
}