#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long s;
    cin >> n >> s;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    long long sum = 0;
    int l = 0;
    long long ans = 0;

    for (int r = 0; r < n; ++r) {
        sum += a[r];
        while (l <= r && sum > s) {
            sum -= a[l];
            ++l;
        }
        long long k = r - l + 1;        // số đoạn good kết thúc tại r
        if (k > 0) ans += k * (k + 1) / 2; // tổng độ dài của các đoạn đó
    }

    cout << ans << "\n";
    return 0;
}
