#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    while (test_cases--) {
        int n;
        cin >> n;
        vector<long long> frequency(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            int c;
            cin >> c;
            if (c <= n) frequency[c]++;
        }
        long long eligible = 0;
        long long answer = 1;
        for (int picked = 0; picked < n; ++picked) {
            eligible += frequency[picked];
            long long choices = eligible - picked;
            if (choices <= 0) {
                answer = 0;
                break;
            }
            answer = answer * (choices % MOD) % MOD;
        }
        cout << answer << '\n';
    }
    return 0;
}
