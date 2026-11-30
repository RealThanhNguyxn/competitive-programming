#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    if (!(cin >> n)) return;
    long long c0 = 0, c1 = 0, c2 = 0;
    for (int i = 0; i < n; ++i) {
        long long w;
        cin >> w;
        long long rem = (w % 3 + 3) % 3;
        if (rem == 0) c0++;
        else if (rem == 1) c1++;
        else if (rem == 2) c2++;
    }
    long long ans = c0;
    long long pairs = min(c1, c2);
    ans += pairs;
    c1 -= pairs;
    c2 -= pairs;
    ans += c1 / 3;
    ans += c2 / 3;
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (cin >> T) {
        while (T--) {
            solve();
        }
    }
    return 0;
}
