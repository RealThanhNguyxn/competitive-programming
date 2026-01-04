#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> freq(101, 0);
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        if (0 <= x && x <= 100) freq[x]++;
    }

    int ans = 0;
    for (int x = 0; x < 100; x++) {
        ans = max(ans, freq[x] + freq[x + 1]);
    }

    cout << ans << "\n";
    return 0;
}
