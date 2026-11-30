#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long n, a, b;
        cin >> n >> a >> b;

        long long ans1 = n * a;
        long long ans2 = (n / 3) * b + (n % 3) * a;
        long long ans3 = ((n + 2) / 3) * b;

        cout << min({ans1, ans2, ans3}) << '\n';
    }

    return 0;
}