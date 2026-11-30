#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    // prevGreater (strictly >)
    vector<int> prevG(n + 1, 0), nextG(n + 1, n + 1);
    {
        vector<int> st;
        st.reserve(n);
        for (int i = 1; i <= n; i++) {
            while (!st.empty() && a[st.back()] <= a[i]) st.pop_back();
            prevG[i] = st.empty() ? 0 : st.back();
            st.push_back(i);
        }
    }
    // nextGreater (strictly >)
    {
        vector<int> st;
        st.reserve(n);
        for (int i = n; i >= 1; i--) {
            while (!st.empty() && a[st.back()] <= a[i]) st.pop_back();
            nextG[i] = st.empty() ? (n + 1) : st.back();
            st.push_back(i);
        }
    }

    // prevEqual (for tie-breaking: i is leftmost maximum)
    vector<int> prevE(n + 1, 0);
    {
        unordered_map<int,int> last;
        last.reserve((size_t)n * 2);
        last.max_load_factor(0.7f);
        for (int i = 1; i <= n; i++) {
            auto it = last.find(a[i]);
            prevE[i] = (it == last.end() ? 0 : it->second);
            last[a[i]] = i;
        }
    }

    const int B = 31; // bits 0..30
    // leftForbidden: max position < i that has a forbidden bit (bit=1 where M has 0)
    vector<int> leftF(n + 1, 0);
    {
        int last1[B];
        for (int b = 0; b < B; b++) last1[b] = 0;

        for (int i = 1; i <= n; i++) {
            int M = a[i];
            int lf = 0;
            for (int b = 0; b < B; b++) {
                if (((M >> b) & 1) == 0) lf = max(lf, last1[b]);
            }
            leftF[i] = lf;

            for (int b = 0; b < B; b++) {
                if ((M >> b) & 1) last1[b] = i;
            }
        }
    }

    // rightForbidden: min position > i that has a forbidden bit
    vector<int> rightF(n + 1, n + 1);
    {
        int next1[B];
        for (int b = 0; b < B; b++) next1[b] = n + 1;

        for (int i = n; i >= 1; i--) {
            int M = a[i];
            int rf = n + 1;
            for (int b = 0; b < B; b++) {
                if (((M >> b) & 1) == 0) rf = min(rf, next1[b]);
            }
            rightF[i] = rf;

            for (int b = 0; b < B; b++) {
                if ((M >> b) & 1) next1[b] = i;
            }
        }
    }

    long long badAll = 0; // subarrays where OR == max (all lengths), counted once via leftmost max
    for (int i = 1; i <= n; i++) {
        int L = max({prevG[i], prevE[i], leftF[i]});
        int R = min(nextG[i], rightF[i]);
        // l in [L+1 .. i], r in [i .. R-1]
        badAll += 1LL * (i - L) * (R - i);
    }

    long long badLenGE2 = badAll - n;                 // remove length-1 subarrays
    long long totalPairs = 1LL * n * (n - 1) / 2;     // l < r
    long long ans = totalPairs - badLenGE2;

    cout << ans << "\n";
    return 0;
}
