#include <bits/stdc++.h>
using namespace std;

vector<int> buildSA(const string& s) {
    int n = s.size();
    vector<int> sa(n), rank_(n), tmp(n);
    iota(sa.begin(), sa.end(), 0);
    for (int i = 0; i < n; i++) rank_[i] = s[i];

    for (int gap = 1; gap < n; gap <<= 1) {
        auto cmp = [&](int a, int b) {
            if (rank_[a] != rank_[b]) return rank_[a] < rank_[b];
            int ra = a + gap < n ? rank_[a + gap] : -1;
            int rb = b + gap < n ? rank_[b + gap] : -1;
            return ra < rb;
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++)
            tmp[sa[i]] = tmp[sa[i-1]] + (cmp(sa[i-1], sa[i]) ? 1 : 0);
        rank_ = tmp;
        if (rank_[sa[n-1]] == n-1) break;
    }
    return sa;
}

vector<int> buildLCP(const string& s, const vector<int>& sa) {
    int n = s.size();
    vector<int> rank_(n), lcp(n, 0);
    for (int i = 0; i < n; i++) rank_[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; i++) {
        if (rank_[i] > 0) {
            int j = sa[rank_[i] - 1];
            while (i + h < n && j + h < n && s[i+h] == s[j+h]) h++;
            lcp[rank_[i]] = h;
            if (h) h--;
        }
    }
    return lcp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();

    vector<int> sa  = buildSA(s);
    vector<int> lcp = buildLCP(s, sa);

    // h[1..n-1] = lcp values, sentinels h[0]=h[n]=0
    vector<int> h(n + 1, 0);
    for (int i = 1; i < n; i++) h[i] = lcp[i];

    // Any substring appears at least once -> candidate = n (full string, count=1)
    long long ans = n;

    // Largest rectangle in histogram
    // k LCP bars => k+1 SA positions => count = right - left (when popping)
    stack<int> st;
    for (int i = 0; i <= n; i++) {
        while (!st.empty() && h[st.top()] > h[i]) {
            int height = h[st.top()]; st.pop();
            int left  = st.empty() ? 0 : st.top();
            long long cnt = i - left; // number of SA positions in range
            ans = max(ans, (long long)height * cnt);
        }
        st.push(i);
    }

    cout << ans << '\n';
}
