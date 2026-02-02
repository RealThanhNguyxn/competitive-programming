#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    string s, cards;
    cin >> s >> cards;

    array<int, 26> avail{};
    array<int, 26> win{};
    for (char c : cards) avail[c - 'a']++;

    int l = 0;
    int exceed = 0;
    long long ans = 0;

    for (int r = 0; r < n; r++) {
        int x = s[r] - 'a';
        int before = win[x];
        int after = before + 1;

        if (before <= avail[x] && after > avail[x]) exceed++;
        win[x]++;

        while (exceed > 0) {
            int y = s[l] - 'a';
            int b = win[y];
            int a = b - 1;

            if (b > avail[y] && a <= avail[y]) exceed--;
            win[y]--;
            l++;
        }

        ans += (r - l + 1);
    }

    cout << ans << "\n";
    return 0;
}
