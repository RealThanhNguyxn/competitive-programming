#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    while (test_cases--) {
        int n;
        long long k;
        cin >> n >> k;
        long long run = 0;
        long long not_greater = 0;
        for (int i = 0; i < n; ++i) {
            long long value;
            cin >> value;
            if (value <= k) {
                ++run;
            } else {
                not_greater += run * (run + 1) / 2;
                run = 0;
            }
        }
        not_greater += run * (run + 1) / 2;
        long long total = (long long)n * (n + 1) / 2;
        cout << total - not_greater << '\n';
    }
    return 0;
}
