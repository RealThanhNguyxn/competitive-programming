#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<long long> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];

        // next smaller-or-equal: first j>i with a[j] <= a[i]
        vector<int> nse(n + 2, n + 1);
        vector<int> st;
        st.reserve(n);
        for (int i = 1; i <= n; ++i) {
            while (!st.empty() && a[st.back()] >= a[i]) {
                nse[st.back()] = i;
                st.pop_back();
            }
            st.push_back(i);
        }

        // next bad jump: first j>i with a[j] > a[j-1] + 1
        vector<int> nextBad(n + 2, n + 1);
        int last = n + 1;
        for (int i = n; i >= 2; --i) {
            if (a[i] > a[i - 1] + 1) last = i;
            nextBad[i - 1] = last;
        }
        nextBad[n] = n + 1;

        // nxt pointer = start of next block in greedy partition
        vector<int> nxt(n + 2, n + 1);
        for (int i = 1; i <= n; ++i) {
            nxt[i] = min(nse[i], nextBad[i]);
        }

        // subtree sizes in forest i -> nxt[i]
        vector<long long> cnt(n + 2, 1);
        for (int i = 1; i <= n; ++i) {
            if (nxt[i] <= n) cnt[nxt[i]] += cnt[i];
        }

        long long ans = 0;
        for (int i = 1; i <= n; ++i) {
            ans += cnt[i] * (long long)(n - i + 1);
        }
        cout << ans << '\n';
    }
    return 0;
}