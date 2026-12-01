#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long a[4];
    for (int i = 0; i < 4; i++) cin >> a[i];
    string s;
    cin >> s;
    long long ans = 0;
    for (char c : s) ans += a[c - '1'];
    cout << ans << "\n";
    return 0;
}