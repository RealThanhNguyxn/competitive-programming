#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;

    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    deque<int> dqMin, dqMax; // store indices, values are monotonic
    long long ans = 0;
    int l = 0;

    for (int r = 0; r < n; r++) {
        while (!dqMin.empty() && a[dqMin.back()] >= a[r]) dqMin.pop_back();
        dqMin.push_back(r);

        while (!dqMax.empty() && a[dqMax.back()] <= a[r]) dqMax.pop_back();
        dqMax.push_back(r);

        while (!dqMin.empty() && !dqMax.empty() && a[dqMax.front()] - a[dqMin.front()] > k) {
            if (dqMin.front() == l) dqMin.pop_front();
            if (dqMax.front() == l) dqMax.pop_front();
            l++;
        }

        ans += (r - l + 1);
    }

    cout << ans << "\n";
    return 0;
}
