#include <bits/stdc++.h>
using namespace std;

long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long P;
    if (!(cin >> P)) return 0;
    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    sort(A.begin(), A.end());

    // D = number of distinct permutations = N! / prod(freq!).
    vector<long long> factorial(N + 1), inv_factorial(N + 1);
    factorial[0] = 1;
    for (int i = 1; i <= N; ++i) factorial[i] = factorial[i - 1] * i % P;
    inv_factorial[N] = mod_pow(factorial[N], P - 2, P);
    for (int i = N; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % P;

    long long distinct_permutations = factorial[N];
    for (int i = 0; i < N; ) {
        int j = i;
        while (j < N && A[j] == A[i]) ++j;
        distinct_permutations = distinct_permutations * inv_factorial[j - i] % P;
        i = j;
    }

    // Prefix sums of the sorted array, modulo P.
    vector<long long> prefix_sum(N + 1, 0);
    for (int i = 0; i < N; ++i) {
        prefix_sum[i + 1] = (prefix_sum[i] + A[i] % P) % P;
    }

    // Inverses of 1..N+1 modulo P (P is prime and larger than N).
    vector<long long> inverse(N + 2, 1);
    for (int i = 2; i <= N + 1; ++i) {
        inverse[i] = P - (P / i) * inverse[P % i] % P;
    }

    int Q;
    cin >> Q;
    while (Q-- > 0) {
        long long M;
        cin >> M;
        long long small_count = upper_bound(A.begin(), A.end(), M) - A.begin();
        long long big_count = N - small_count;
        // Each small element precedes all big ones in a 1/(b+1) share.
        long long answer = prefix_sum[small_count] * distinct_permutations % P;
        answer = answer * inverse[big_count + 1] % P;
        cout << answer << '\n';
    }
    return 0;
}
