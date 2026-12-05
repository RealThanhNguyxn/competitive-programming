#include <bits/stdc++.h>
using namespace std;

static bool canMake(int k, const array<int, 10>& cnt, int n) {
    if (4LL * k > n) return false;

    int c0 = cnt[0];
    int c1 = cnt[1];
    int s05 = 0;
    for (int d = 0; d <= 5; ++d) s05 += cnt[d];

    int L = 0;
    L = max(L, k - c1);
    L = max(L, 2 * k - c0 - c1);
    L = max(L, 3 * k - s05);

    int R = min(k, c0);

    return L <= R;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        array<int, 10> cnt{};
        for (char ch : s) cnt[ch - '0']++;

        int lo = 0, hi = n / 4;
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (canMake(mid, cnt, n)) lo = mid;
            else hi = mid - 1;
        }

        cout << lo << '\n';
    }
    return 0;
}