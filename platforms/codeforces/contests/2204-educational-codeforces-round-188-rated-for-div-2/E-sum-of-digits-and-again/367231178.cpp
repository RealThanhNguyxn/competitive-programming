#include <bits/stdc++.h>
using namespace std;

int digitSum(int x) {
    int s = 0;
    while (x > 0) {
        s += x % 10;
        x /= 10;
    }
    return s;
}

void solve() {
    string s;
    cin >> s;
    int n = (int)s.size();

    if (n == 1) {
        cout << s << '\n';
        return;
    }

    vector<int> cnt(10, 0);
    int totalSum = 0;
    for (char c : s) {
        int d = c - '0';
        cnt[d]++;
        totalSum += d;
    }

    for (int y = 1; y <= 9 * n; y++) {
        // Build tail = S(y)
        string tail = to_string(y);
        int cur = y;
        while (cur > 9) {
            cur = digitSum(cur);
            tail += to_string(cur);
        }

        vector<int> need(10, 0);
        int tailSum = 0;
        for (char c : tail) {
            int d = c - '0';
            need[d]++;
            tailSum += d;
        }

        bool ok = true;
        for (int d = 0; d <= 9; d++) {
            if (need[d] > cnt[d]) {
                ok = false;
                break;
            }
        }

        // leftover digits must form X, so their digit sum must be y
        if (ok && totalSum - tailSum == y) {
            string prefix;
            for (int d = 9; d >= 0; d--) {
                prefix.append(cnt[d] - need[d], char('0' + d));
            }
            cout << prefix + tail << '\n';
            return;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}