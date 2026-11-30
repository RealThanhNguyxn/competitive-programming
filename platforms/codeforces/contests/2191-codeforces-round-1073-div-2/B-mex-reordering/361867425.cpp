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
        vector<int> cnt(n + 2, 0);
        for (int i = 0; i < n; i++) {
            int a;
            cin >> a;
            if (0 <= a && a <= n + 1) cnt[a]++;
        }

        int mex = 0;
        while (mex < (int)cnt.size() && cnt[mex] > 0) mex++;

        if (mex == 0) {
            cout << "NO\n";
        } else if (mex == 1) {
            cout << (cnt[0] == 1 ? "YES\n" : "NO\n");
        } else {
            cout << "YES\n";
        }
    }
    return 0;
}
