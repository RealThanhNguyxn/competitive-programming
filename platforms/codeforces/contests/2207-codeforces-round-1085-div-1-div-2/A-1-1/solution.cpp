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

        vector<int> pos;
        for (int i = 0; i < n; ++i) {
            if (s[i] == '1') pos.push_back(i);
        }

        if (pos.empty()) {
            cout << 0 << ' ' << 0 << '\n';
            continue;
        }

        int mn = 0, mx = 0;

        int start = pos[0];
        int last = pos[0];

        for (int i = 1; i < (int)pos.size(); ++i) {
            if (pos[i] - pos[i - 1] <= 2) {
                last = pos[i];
            } else {
                int len = last - start + 1;
                mx += len;
                mn += (len + 2) / 2;

                start = last = pos[i];
            }
        }

        int len = last - start + 1;
        mx += len;
        mn += (len + 2) / 2;

        cout << mn << ' ' << mx << '\n';
    }

    return 0;
}