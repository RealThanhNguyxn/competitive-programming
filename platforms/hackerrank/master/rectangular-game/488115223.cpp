#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    long long minA = LLONG_MAX, minB = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        long long a, b;
        cin >> a >> b;
        minA = min(minA, a);
        minB = min(minB, b);
    }
    // Every rectangle is anchored at (1,1), so cell (u,v) has value N
    // iff u <= min a_i and v <= min b_i.
    cout << minA * minB << "\n";
    return 0;
}
