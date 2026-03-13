#include <bits/stdc++.h>
using namespace std;

using ll = long long;

static vector<ll> ask(const string& s) {
    cout << "? " << s << '\n';
    cout.flush();

    int k;
    cin >> k;
    if (k == -1) exit(0);

    vector<ll> b(k);
    for (int i = 0; i < k; ++i) cin >> b[i];
    return b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<ll> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        vector<ll> qL  = ask("L");
        vector<ll> qR  = ask("R");
        vector<ll> qLR = ask("LR");

        vector<int> ans(n, -1);

        // Snakes that survive L are exactly the snakes present in LR,
        // and LR places them back at their original positions.
        int p = 0;
        for (int i = 0; i < n; ++i) {
            while (p < (int)qLR.size() && qLR[p] < a[i]) ++p;
            if (p < (int)qLR.size() && qLR[p] == a[i]) {
                ans[i] = (int)(a[i] - qL[p]);
                ++p;
            }
        }

        // Force some unresolved snakes to be 2.
        for (int i = 1; i < n; ++i) {
            if (ans[i] != -1) continue;
            ll d = a[i] - a[i - 1];

            if (d == 1 && (ans[i - 1] == 1 || ans[i - 1] == -1)) {
                ans[i] = 2;
            } else if (d == 2 && ans[i - 1] == 0) {
                ans[i] = 2;
            }
        }

        // Remaining unresolved snakes are only 01 / 02 cases.
        // For them, query R resolves the speed, except the ambiguous 020 case
        // which we check at the end.
        for (int i = 0; i < n; ++i) {
            if (ans[i] != -1) continue;

            // The first snake is never unresolved, so skipping the leftmost
            // returned survivor is safe.
            auto it = lower_bound(qR.begin() + 1, qR.end(), a[i]);
            ans[i] = (int)(*it - a[i]);
        }

        // The only impossible case: three consecutive positions with 0 ? 0.
        bool impossible = false;
        for (int i = 0; i + 2 < n; ++i) {
            if (a[i] + 1 == a[i + 1] &&
                a[i + 1] + 1 == a[i + 2] &&
                ans[i] == 0 &&
                ans[i + 2] == 0 &&
                ans[i + 1] != 0) {
                impossible = true;
            }
        }

        if (impossible) {
            cout << "! -1\n";
        } else {
            cout << "! ";
            for (int i = 0; i < n; ++i) {
                cout << ans[i] << (i + 1 == n ? '\n' : ' ');
            }
        }
        cout.flush();
    }
    return 0;
}