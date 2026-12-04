#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using ld = long double;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int64 n, m;
    if (!(cin >> n >> m)) return 0;
    int64 D = n - 1;
    int64 total = 0;
    for (int64 c = 0; c < m; c++) {
        int64 closeCnt = 0;
        for (int64 g = c - 1; g <= c + 1; g++) if (g >= 0 && g < m) closeCnt++;
        total += closeCnt * D;
        int64 rightCnt = m - c - 2;
        if (rightCnt > 0) total += rightCnt * max(D, m - 1 - c);
        int64 leftCnt = c - 1;
        if (leftCnt > 0) total += leftCnt * max(D, c);
    }
    ld ans = (ld)total / ((ld)m * (ld)m);
    const char* outPath = getenv("OUTPUT_PATH");
    ofstream fout;
    if (outPath) fout.open(outPath);
    ostream& out = outPath ? fout : cout;
    out << fixed << setprecision(10) << ans << "\n";
    return 0;
}
