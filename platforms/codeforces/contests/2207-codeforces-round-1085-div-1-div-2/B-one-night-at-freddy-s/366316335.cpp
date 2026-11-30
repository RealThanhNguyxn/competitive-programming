#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m, l;
        cin >> n >> m >> l;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        vector<int> lvl(m, 0);
        int curr = n;   // flashes still remaining
        int ptr = 0;    // next flash time index

        for (int sec = 1; sec <= l; ++sec) {
            // adversary move: increase the (curr+1)-th largest
            lvl[min(m, curr + 1) - 1]++;
            sort(lvl.rbegin(), lvl.rend());

            // our move if this second is a flash time
            if (ptr < n && a[ptr] == sec) {
                lvl[0] = 0; // flash the current largest
                sort(lvl.rbegin(), lvl.rend());
                ptr++;
                curr--;
            }
        }

        cout << lvl[0] << '\n';
    }

    return 0;
}