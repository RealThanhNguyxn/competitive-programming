#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    if (k == 0) {
        cout << 0 << "\n";
        return 0;
    }

    const int MAXA = 100000;
    vector<int> cnt(MAXA + 1, 0);

    int l = 0;
    int distinct = 0;
    long long ans = 0;

    for (int r = 0; r < n; r++) {
        if (cnt[a[r]] == 0) distinct++;
        cnt[a[r]]++;

        while (distinct > k) {
            cnt[a[l]]--;
            if (cnt[a[l]] == 0) distinct--;
            l++;
        }

        ans += (long long)(r - l + 1);
    }

    cout << ans << "\n";
    return 0;
}
