#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        vector<int> zeroPos, onePos;
        for (int i = 0; i < n; ++i) {
            if (s[i] == '0') zeroPos.push_back(i + 1);
            else onePos.push_back(i + 1);
        }

        int cnt1 = (int)onePos.size();

        // Impossible condition
        if ((n % 2 == 1) && (cnt1 % 2 == 1)) {
            cout << -1 << '\n';
            continue;
        }

        // Prefer a direct valid construction:
        // 1) choose all zeros if cnt0 is odd
        // 2) otherwise choose all ones (then cnt1 must be even)
        if ((int)zeroPos.size() % 2 == 1) {
            cout << zeroPos.size() << '\n';
            for (int i = 0; i < (int)zeroPos.size(); ++i) {
                if (i) cout << ' ';
                cout << zeroPos[i];
            }
            cout << '\n';
        } else {
            cout << onePos.size() << '\n';
            for (int i = 0; i < (int)onePos.size(); ++i) {
                if (i) cout << ' ';
                cout << onePos[i];
            }
            cout << '\n';
        }
    }

    return 0;
}