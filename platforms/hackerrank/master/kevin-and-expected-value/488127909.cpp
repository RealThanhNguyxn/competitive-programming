#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using ld = long double;

ld gfun(ld x) { return sqrtl(4.0L * x + 1.0L); }
ld g1(ld x) { return 2.0L / sqrtl(4.0L * x + 1.0L); }
ld g3(ld x) { ld u = 4.0L * x + 1.0L; return 24.0L / (u * u * sqrtl(u)); }
ld g5(ld x) { ld u = 4.0L * x + 1.0L; return 3360.0L / (u * u * u * u * sqrtl(u)); }
ld g7(ld x) { ld u = 4.0L * x + 1.0L; return 1330560.0L / (u * u * u * u * u * u * sqrtl(u)); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    vector<int64> queries(T);
    for (int i = 0; i < T; i++) cin >> queries[i];

    const char* outPath = getenv("OUTPUT_PATH");
    ofstream fout;
    if (outPath) fout.open(outPath);
    ostream& out = outPath ? fout : cout;

    const int64 K = 2000;
    const int64 SWEEP_LIMIT = 5000000;
    vector<ld> answers(T);

    vector<int> smallIdx;
    for (int i = 0; i < T; i++) if (queries[i] <= SWEEP_LIMIT) smallIdx.push_back(i);
    sort(smallIdx.begin(), smallIdx.end(), [&](int a, int b) { return queries[a] < queries[b]; });
    ld running = 0.0L;
    int64 cur = 0;
    for (int id : smallIdx) {
        int64 n = queries[id];
        while (cur < n) {
            running += gfun((ld)cur);
            cur++;
        }
        answers[id] = ((ld)n - 2.0L + running) / (2.0L * (ld)n);
    }

    ld prefixK = 0.0L;
    for (int64 r = 0; r < K; r++) prefixK += gfun((ld)r);

    for (int i = 0; i < T; i++) {
        int64 n = queries[i];
        if (n <= SWEEP_LIMIT) continue;
        ld a = (ld)K;
        ld b = (ld)(n - 1);
        ld integral = (powl(4.0L * b + 1.0L, 1.5L) - powl(4.0L * a + 1.0L, 1.5L)) / 6.0L;
        ld tail = integral + (gfun(a) + gfun(b)) / 2.0L
            + (g1(b) - g1(a)) / 12.0L
            - (g3(b) - g3(a)) / 720.0L
            + (g5(b) - g5(a)) / 30240.0L
            - (g7(b) - g7(a)) / 1209600.0L;
        ld total = prefixK + tail;
        answers[i] = ((ld)n - 2.0L + total) / (2.0L * (ld)n);
    }

    out << fixed << setprecision(10);
    for (int i = 0; i < T; i++) out << answers[i] << "\n";
    return 0;
}
