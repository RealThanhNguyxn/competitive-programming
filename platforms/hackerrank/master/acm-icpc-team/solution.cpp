#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int chunks = (m + 63) / 64;
    vector<vector<unsigned long long>> a(n, vector<unsigned long long>(chunks, 0ULL));

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < m; j++) {
            if (s[j] == '1') {
                int c = j / 64;
                int b = j % 64;
                a[i][c] |= (1ULL << b);
            }
        }
    }

    int best = 0;
    long long cnt = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int topics = 0;
            for (int k = 0; k < chunks; k++) {
                unsigned long long x = a[i][k] | a[j][k];
                topics += __builtin_popcountll(x);
            }
            if (topics > best) {
                best = topics;
                cnt = 1;
            } else if (topics == best) {
                cnt++;
            }
        }
    }

    cout << best << "\n" << cnt << "\n";
    return 0;
}
