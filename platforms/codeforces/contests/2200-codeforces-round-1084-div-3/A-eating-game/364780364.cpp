#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        vector<int> win(n, 0);

        for (int s = 0; s < n; s++) {
            vector<int> b = a;
            int rem = 0;
            for (int x : b) rem += x;

            int i = s, last = -1;
            while (rem > 0) {
                if (b[i] > 0) {
                    b[i]--;
                    rem--;
                    last = i;
                }
                i++;
                if (i == n) i = 0;
            }
            win[last] = 1;
        }

        int ans = 0;
        for (int x : win) ans += x;
        cout << ans << "\n";
    }
    return 0;
}