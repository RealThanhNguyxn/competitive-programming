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
        vector<int> p(n);
        for (int i = 0; i < n; i++) cin >> p[i];

        int maxv = -1, maxpos = -1;
        int L = 0, R = 0;
        bool found = false;

        for (int i = n - 1; i >= 0; i--) {
            if (p[i] > maxv) {
                maxv = p[i];
                maxpos = i;
            } else if (p[i] < maxv) {
                L = i;
                R = maxpos;
                found = true; // 계속 갱신 -> 끝나면 가장 왼쪽 L이 남음
            }
        }

        if (found) {
            reverse(p.begin() + L, p.begin() + R + 1);
        }

        for (int i = 0; i < n; i++) {
            cout << p[i] << (i + 1 == n ? '\n' : ' ');
        }
    }
    return 0;
}
