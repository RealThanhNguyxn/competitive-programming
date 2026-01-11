#include <bits/stdc++.h>
using namespace std;

long long sum_mul(long long k, long long n) {
    long long m = (n - 1) / k;
    return k * m * (m + 1) / 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long N;
        cin >> N;
        cout << (sum_mul(3, N) + sum_mul(5, N) - sum_mul(15, N)) << "\n";
    }
    return 0;
}
