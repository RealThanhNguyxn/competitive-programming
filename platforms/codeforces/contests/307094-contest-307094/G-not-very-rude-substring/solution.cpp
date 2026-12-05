#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long c;
    cin >> n >> c;

    string s;
    cin >> s;

    int l = 0;
    long long cntA = 0, cntB = 0, pairs = 0;
    int best = 0;

    for (int r = 0; r < n; r++) {
        if (s[r] == 'a') {
            cntA++;
        } else if (s[r] == 'b') {
            pairs += cntA;
            cntB++;
        }

        while (pairs > c) {
            if (s[l] == 'a') {
                pairs -= cntB;
                cntA--;
            } else if (s[l] == 'b') {
                cntB--;
            }
            l++;
        }

        best = max(best, r - l + 1);
    }

    cout << best << "\n";
    return 0;
}
