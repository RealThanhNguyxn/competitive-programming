#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    while (test_cases--) {
        int n, k;
        cin >> n >> k;
        vector<long long> counts(k, 0);
        counts[0] = 1;
        long long remainder = 0;
        long long answer = 0;
        for (int i = 0; i < n; ++i) {
            long long value;
            cin >> value;
            remainder = (remainder + value) % k;
            answer += counts[remainder];
            counts[remainder]++;
        }
        cout << answer << '\n';
    }
    return 0;
}
