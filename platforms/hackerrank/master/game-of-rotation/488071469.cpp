#include <bits/stdc++.h>
using namespace std;

string to_string_int128(__int128 value) {
    if (value == 0) return "0";
    bool negative = value < 0;
    if (negative) value = -value;
    string digits;
    while (value > 0) {
        int digit = (int)(value % 10);
        digits.push_back('0' + digit);
        value /= 10;
    }
    if (negative) digits.push_back('-');
    reverse(digits.begin(), digits.end());
    return digits;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n);
    __int128 total = 0;
    __int128 current = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        total += a[i];
        current += (__int128)(i + 1) * a[i];
    }
    // Rotating left by one: F(k+1) = F(k) - total + n * a[k].
    __int128 best = current;
    for (int k = 0; k + 1 < n; ++k) {
        current = current - total + (__int128)n * a[k];
        if (current > best) best = current;
    }
    cout << to_string_int128(best) << '\n';
    return 0;
}
