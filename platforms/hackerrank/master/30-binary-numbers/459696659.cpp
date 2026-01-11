#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;

    int best = 0, cur = 0;
    while (n > 0) {
        if (n & 1LL) {
            cur++;
            best = max(best, cur);
        } else {
            cur = 0;
        }
        n >>= 1LL;
    }

    cout << best << "\n";
    return 0;
}
