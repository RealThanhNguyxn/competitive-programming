#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

int64 binom(int n, int k) {
    if (k < 0 || k > n) return 0;
    if (k > n - k) k = n - k;
    i128 res = 1;
    for (int i = 1; i <= k; i++) {
        res = res * (n - k + i) / i;
    }
    return (int64)res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int64> p(n);
    for (int i = 0; i < n; i++) cin >> p[i];

    const char* outPath = getenv("OUTPUT_PATH");
    ofstream fout;
    if (outPath) fout.open(outPath);
    ostream& out = outPath ? fout : cout;

    bool sorted = true;
    for (int i = 1; i < n; i++) if (p[i] < p[i - 1]) sorted = false;
    if (sorted) {
        out << "0.000000\n";
        return 0;
    }
    map<int64, int> cnt;
    for (auto x : p) cnt[x]++;
    i128 ans = 1;
    int remaining = n;
    for (auto& kv : cnt) {
        ans *= binom(remaining, kv.second);
        remaining -= kv.second;
    }
    int64 ansInt = (int64)ans;
    out << ansInt << ".000000\n";
    return 0;
}
