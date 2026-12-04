#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        int64 K;
        cin >> N >> K;
        string S;
        cin >> S;
        vector<int> pref(N + 1, 0);
        for (int i = 0; i < N; i++) pref[i + 1] = pref[i] + (S[i] == '1');
        int64 cnt = 0;
        for (int i = 0; i < N; i++) {
            if (S[i] != '1') continue;
            int lo = (int)max<int64>(0, i - K);
            int hi = (int)min<int64>(N - 1, i + K);
            cnt += pref[hi + 1] - pref[lo];
        }
        int64 den = (int64)N * N;
        if (cnt == 0) {
            cout << "0/1\n";
        } else {
            int64 g = gcd(cnt, den);
            cout << cnt / g << "/" << den / g << "\n";
        }
    }
    return 0;
}
