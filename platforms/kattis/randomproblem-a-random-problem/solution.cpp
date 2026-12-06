
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int p;
    cin >> p;

    vector<int> s(p);
    for (int &x : s) cin >> x;

    int need = (p + 39) / 40 + 1;

    int cnt[1000] = {};
    int firstAt[1000] = {};
    int seen[1000] = {};
    int epoch = 0;

    bool found = false;
    tuple<int, int, int> best;

    int A, B, C, N, M;

    vector<int> touched;
    touched.reserve(1000);

    for (int n = 1; n < p; ++n) {
        for (int m = 1; n + m < p; ++m) {

            int len = p - n - m;
            if (len < need) continue;

            ++epoch;
            touched.clear();

            // 10-bit masks for the three correlation rules.
            uint16_t ab[100] = {};
            uint16_t bc[100] = {};
            uint16_t ac[100] = {};

            // Build frequency and relationship tables.
            for (int i = 0; i < len; ++i) {
                int a = s[i];
                int b = s[i + n];
                int c = s[i + n + m];

                int key = a * 100 + b * 10 + c;

                if (seen[key] != epoch) {
                    seen[key] = epoch;
                    cnt[key] = 0;
                    firstAt[key] = i;
                    touched.push_back(key);
                }

                ++cnt[key];

                ab[a * 10 + b] |= (1u << c);
                bc[b * 10 + c] |= (1u << a);
                ac[a * 10 + c] |= (1u << b);
            }

            // Find valid correlations.
            for (int key : touched) {
                if (cnt[key] < need) continue;

                int a = key / 100;
                int b = (key / 10) % 10;
                int c = key % 10;

                if (ab[a * 10 + b] != (1u << c))
                    continue;

                if (bc[b * 10 + c] != (1u << a))
                    continue;

                if (ac[a * 10 + c] != (1u << b))
                    continue;

                // Earliest complete occurrence, then n, then m.
                auto cur = make_tuple(firstAt[key], n, m);

                if (!found || cur < best) {
                    found = true;
                    best = cur;

                    A = a;
                    B = b;
                    C = c;
                    N = n;
                    M = m;
                }
            }
        }
    }

    if (!found) {
        cout << "random sequence\n";
    } else {
        cout << "triple correlation "
             << A << '(' << N << ')'
             << B << '(' << M << ')'
             << C << " found\n";
    }

    return 0;
}
