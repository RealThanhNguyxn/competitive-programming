#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long s;
    cin >> n >> s;

    vector<long long> w(n), c(n);
    for (int i = 0; i < n; i++) cin >> w[i];
    for (int i = 0; i < n; i++) cin >> c[i];

    long long sumW = 0, sumC = 0, ans = 0;
    int l = 0;

    for (int r = 0; r < n; r++) {
        sumW += w[r];
        sumC += c[r];

        while (sumW > s && l <= r) {
            sumW -= w[l];
            sumC -= c[l];
            l++;
        }

        // nếu không có đoạn hợp lệ nào, ans vẫn = 0
        ans = max(ans, sumC);
    }

    cout << ans << "\n";
    return 0;
}
