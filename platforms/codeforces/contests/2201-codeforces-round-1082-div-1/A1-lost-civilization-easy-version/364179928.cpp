#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];

        deque<pair<long long, int>> dq; 
        // (root_value, end_index)

        for (int i = n; i >= 1; --i) {
            int endPos = i;

            while (!dq.empty() && dq.front().first == a[i] + 1) {
                endPos = dq.front().second;
                dq.pop_front();
            }

            dq.push_front({a[i], endPos});
        }

        cout << dq.size() << '\n';
    }

    return 0;
}