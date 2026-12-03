#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_mul(long long a, long long b) {
    return (__int128)(a % MOD) * (b % MOD) % MOD;
}

long long intersection_size(long long l1, long long r1, long long l2, long long r2) {
    long long lo = max(l1, l2);
    long long hi = min(r1, r2);
    return hi >= lo ? hi - lo + 1 : 0;
}

long long intersection_size3(long long l1, long long r1, long long l2, long long r2,
                             long long l3, long long r3) {
    long long lo = max(l1, max(l2, l3));
    long long hi = min(r1, min(r2, r3));
    return hi >= lo ? hi - lo + 1 : 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    while (test_cases--) {
        long long L[4], R[4], n[4];
        for (int i = 0; i < 4; ++i) {
            cin >> L[i] >> R[i];
            n[i] = R[i] - L[i] + 1;
        }
        long long total = mod_mul(mod_mul(n[0], n[1]), mod_mul(n[2], n[3]));

        // Inclusion-exclusion over the four equality edges of the cycle.
        long long pair12 = intersection_size(L[0], R[0], L[1], R[1]);
        long long pair23 = intersection_size(L[1], R[1], L[2], R[2]);
        long long pair34 = intersection_size(L[2], R[2], L[3], R[3]);
        long long pair41 = intersection_size(L[3], R[3], L[0], R[0]);

        long long singles = 0;
        singles = (singles + mod_mul(pair12, mod_mul(n[2], n[3]))) % MOD;
        singles = (singles + mod_mul(pair23, mod_mul(n[3], n[0]))) % MOD;
        singles = (singles + mod_mul(pair34, mod_mul(n[0], n[1]))) % MOD;
        singles = (singles + mod_mul(pair41, mod_mul(n[1], n[2]))) % MOD;

        long long adjacent_pairs = 0;
        adjacent_pairs = (adjacent_pairs + mod_mul(intersection_size3(L[0], R[0], L[1], R[1], L[2], R[2]), n[3])) % MOD;
        adjacent_pairs = (adjacent_pairs + mod_mul(intersection_size3(L[1], R[1], L[2], R[2], L[3], R[3]), n[0])) % MOD;
        adjacent_pairs = (adjacent_pairs + mod_mul(intersection_size3(L[2], R[2], L[3], R[3], L[0], R[0]), n[1])) % MOD;
        adjacent_pairs = (adjacent_pairs + mod_mul(intersection_size3(L[3], R[3], L[0], R[0], L[1], R[1]), n[2])) % MOD;

        long long opposite_pairs = (mod_mul(pair12, pair34) + mod_mul(pair23, pair41)) % MOD;

        long long lo_all = max(max(L[0], L[1]), max(L[2], L[3]));
        long long hi_all = min(min(R[0], R[1]), min(R[2], R[3]));
        long long all_equal = hi_all >= lo_all ? hi_all - lo_all + 1 : 0;

        // Triples and the quadruple collapse to -3 * all_equal.
        long long answer = (total - singles + adjacent_pairs + opposite_pairs - 3 * (all_equal % MOD)) % MOD;
        if (answer < 0) answer += MOD;
        cout << answer << '\n';
    }
    return 0;
}
