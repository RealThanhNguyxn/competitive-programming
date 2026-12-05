#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

long long modpow(long long b, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<int> freq(n + 1, 0);
    for (int c : a) freq[c]++;
    bool allDistinct = true;
    for (int c = 1; c <= n; c++) if (freq[c] > 1) allDistinct = false;
    if (allDistinct) {
        long long ans = (modpow(2, n) - 1 - n) % MOD;
        if (ans < 0) ans += MOD;
        cout << ans << "\n";
        return 0;
    }
    // duplicated array, rainbow suffix lengths R[i] for cycle positions i=1..n
    vector<int> last(n + 1, -1000000000);
    vector<int> Rdup(2 * n, 0);
    int left = 0;
    for (int i = 0; i < 2 * n; i++) {
        int c = a[i % n];
        left = max(left, last[c] + 1);
        Rdup[i] = i - left + 1;
        last[c] = i;
    }
    vector<int> R(n + 1, 0); // 1-based
    int Rmax = 0;
    for (int i = 1; i <= n; i++) {
        R[i] = Rdup[n + i - 1];
        Rmax = max(Rmax, R[i]);
    }
    int Smax = min(R[n], n - 1);
    // D0 = length of initial distinct prefix; thresholds thr_t = R[t]-t for t<=D0
    vector<int> seen(n + 1, 0);
    int D0 = 0;
    for (int i = 0; i < n; i++) {
        if (seen[a[i]]) break;
        seen[a[i]] = 1;
        D0++;
    }
    vector<int> thrs;
    for (int t = 1; t <= D0; t++) thrs.push_back(R[t] - t);
    sort(thrs.begin(), thrs.end());
    thrs.erase(unique(thrs.begin(), thrs.end()), thrs.end());
    int C = (int)thrs.size() + 1; // classes of s
    vector<int> repS(C, 0);
    for (int c = 1; c < C; c++) repS[c] = thrs[c - 1] + 1;
    vector<int> classOf(Smax + 1, 0);
    for (int s = 0; s <= Smax; s++) {
        classOf[s] = (int)(lower_bound(thrs.begin(), thrs.end(), s) - thrs.begin());
    }
    int ringSize = Rmax + 3;
    vector<vector<long long>> ring(C, vector<long long>(ringSize, 0));
    vector<long long> total(C, 1); // total_0 = 1
    for (int c = 0; c < C; c++) ring[c][0] = 1; // P[0]
    long long trace = 0;
    if (Smax == n - 1) trace = (trace + 1) % MOD; // s = n-1: total_0 = 1
    for (int i = 1; i <= n; i++) {
        for (int c = 0; c < C; c++) {
            auto getP = [&](int k) -> long long {
                if (k < 0) return 0;
                return ring[c][k % ringSize];
            };
            long long pref;
            if (R[i] >= i) pref = getP(i - 2) + (repS[c] <= R[i] - i ? 1 : 0);
            else pref = getP(i - 2) - getP(i - R[i] - 2);
            long long nt = (total[c] + pref) % MOD;
            if (nt < 0) nt += MOD;
            total[c] = nt;
            ring[c][i % ringSize] = (getP(i - 1) + nt) % MOD;
        }
        int sNeed = n - i - 1;
        if (sNeed >= 0 && sNeed <= Smax) {
            trace = (trace + total[classOf[sNeed]]) % MOD;
        }
    }
    // subtract valid subsets with |S| < 2 (count0 = 0: not all distinct)
    int cnt2 = 0;
    bool has3 = false;
    for (int c = 1; c <= n; c++) {
        if (freq[c] >= 3) has3 = true;
        if (freq[c] == 2) cnt2++;
    }
    long long count1 = 0;
    if (!has3) {
        if (cnt2 == 0) count1 = n;
        else if (cnt2 == 1) count1 = 2;
    }
    long long answer = (trace - count1) % MOD;
    if (answer < 0) answer += MOD;
    cout << answer << "\n";
    return 0;
}
