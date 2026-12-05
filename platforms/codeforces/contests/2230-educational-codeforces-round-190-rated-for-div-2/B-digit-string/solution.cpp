#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string s;
        cin >> s;

        int n = s.size();

        int totalOdd = 0;
        for (char c : s) {
            if (c == '1' || c == '3') totalOdd++;
        }

        int best = 0;
        int count2 = 0;
        int oddLeft = 0;

        // split trước ký tự hiện tại
        for (int i = 0; i <= n; i++) {
            int oddRight = totalOdd - oddLeft;
            best = max(best, count2 + oddRight);

            if (i == n) break;

            if (s[i] == '2') count2++;
            if (s[i] == '1' || s[i] == '3') oddLeft++;
        }

        cout << n - best << '\n';
    }

    return 0;
}