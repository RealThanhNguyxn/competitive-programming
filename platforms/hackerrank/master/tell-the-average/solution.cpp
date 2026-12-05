#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    // The combine step a + b + a*b equals (a + 1)(b + 1) - 1, so after
    // folding the whole list the value is prod(L[i] + 1) - 1 for every
    // permutation, and the average is that same value.
    long long product = 1;
    for (int i = 0; i < n; ++i) {
        long long value;
        cin >> value;
        product = product * ((value + 1) % MOD) % MOD;
    }
    long long answer = (product - 1 + MOD) % MOD;
    cout << answer << '\n';
    return 0;
}
