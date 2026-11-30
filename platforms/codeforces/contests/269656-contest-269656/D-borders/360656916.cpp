#include <bits/stdc++.h>
using namespace std;

// Build suffix array in O(n log n) using doubling + counting sort (radix sort).
static void counting_sort(vector<int>& sa, const vector<int>& rnk, int k, int maxRank) {
    int n = (int)sa.size();
    vector<int> tmp(n);

    auto key2 = [&](int i) -> int {
        int j = i + k;
        return (j < n) ? (rnk[j] + 1) : 0; // 0 for "no rank"
    };

    vector<int> cnt(maxRank + 2, 0);
    for (int x : sa) cnt[key2(x)]++;
    for (int i = 1; i < (int)cnt.size(); i++) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; i--) {
        int x = sa[i];
        tmp[--cnt[key2(x)]] = x;
    }
    sa.swap(tmp);

    auto key1 = [&](int i) -> int { return rnk[i] + 1; };
    vector<int> cnt1(maxRank + 2, 0);
    for (int x : sa) cnt1[key1(x)]++;
    for (int i = 1; i < (int)cnt1.size(); i++) cnt1[i] += cnt1[i - 1];
    for (int i = n - 1; i >= 0; i--) {
        int x = sa[i];
        tmp[--cnt1[key1(x)]] = x;
    }
    sa.swap(tmp);
}

static vector<int> build_sa(const string& s) {
    int n = (int)s.size();
    vector<int> sa(n), rnk(n), tmp(n);
    for (int i = 0; i < n; i++) sa[i] = i;

    for (int i = 0; i < n; i++) rnk[i] = s[i] - 'a';

    int maxRank = 25;
    for (int k = 1; k < n; k <<= 1) {
        counting_sort(sa, rnk, k, maxRank);

        tmp[sa[0]] = 0;
        int classes = 1;

        auto r2 = [&](int i) -> int { return (i + k < n) ? rnk[i + k] : -1; };

        for (int i = 1; i < n; i++) {
            int a = sa[i - 1], b = sa[i];
            if (rnk[a] != rnk[b] || r2(a) != r2(b)) classes++;
            tmp[b] = classes - 1;
        }
        rnk.swap(tmp);
        maxRank = classes - 1;
        if (maxRank == n - 1) break;
    }
    return sa;
}

static vector<int> build_lcp(const string& s, const vector<int>& sa) {
    int n = (int)s.size();
    vector<int> inv(n);
    for (int i = 0; i < n; i++) inv[sa[i]] = i;

    vector<int> lcp(n, 0); // lcp[i] = LCP(sa[i], sa[i-1]), lcp[0]=0
    int h = 0;
    for (int i = 0; i < n; i++) {
        int p = inv[i];
        if (p == 0) continue;
        int j = sa[p - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcp[p] = h;
        if (h) h--;
    }
    return lcp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();

    auto sa = build_sa(s);
    auto lcp = build_lcp(s, sa);

    // a[i] = lcp[i+1] for i=0..n-2
    int m = max(0, n - 1);
    vector<int> a(m);
    for (int i = 0; i < m; i++) a[i] = lcp[i + 1];

    // Sum of minimums over all subarrays of a[]
    vector<int> prevLess(m), nextLessEq(m);
    vector<int> st;

    // prev strictly less: pop >=
    st.clear();
    for (int i = 0; i < m; i++) {
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        prevLess[i] = st.empty() ? -1 : st.back();
        st.push_back(i);
    }

    // next less or equal: pop >
    st.clear();
    for (int i = m - 1; i >= 0; i--) {
        while (!st.empty() && a[st.back()] > a[i]) st.pop_back();
        nextLessEq[i] = st.empty() ? m : st.back();
        st.push_back(i);
    }

    unsigned long long sumPairsLCP = 0;
    for (int i = 0; i < m; i++) {
        unsigned long long left = (unsigned long long)(i - prevLess[i]);
        unsigned long long right = (unsigned long long)(nextLessEq[i] - i);
        sumPairsLCP += (unsigned long long)a[i] * left * right;
    }

    unsigned long long totalSubstrings = (unsigned long long)n * (n + 1ULL) / 2ULL;
    unsigned long long ans = totalSubstrings + sumPairsLCP;

    cout << ans << "\n";
    return 0;
}
