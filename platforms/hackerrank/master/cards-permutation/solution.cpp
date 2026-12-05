#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
using ll = long long;

const ll MOD = 1000000007;

// Binary Indexed Tree (Fenwick Tree) for O(log N) dynamic counts
struct BIT {
    int n;
    vector<int> tree;
    BIT(int n) : n(n), tree(n + 1, 0) {}
    
    void add(int i, int delta) {
        for (; i <= n; i += i & -i) tree[i] += delta;
    }
    
    int query(int i) {
        int sum = 0;
        for (; i > 0; i -= i & -i) sum += tree[i];
        return sum;
    }
};

int main() {
    // Esport-level Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    if (!(cin >> N)) return 0;

    vector<int> A(N + 1);
    vector<bool> present(N + 1, false);
    int K = 0;

    for (int i = 1; i <= N; ++i) {
        cin >> A[i];
        if (A[i] > 0) present[A[i]] = true;
        else K++;
    }

    // Collect all missing numbers in sorted order
    vector<int> S;
    S.reserve(K);
    for (int i = 1; i <= N; ++i) {
        if (!present[i]) S.push_back(i);
    }

    // Precompute factorials for O(1) access
    vector<ll> fac(N + 1);
    fac[0] = 1;
    for (int i = 1; i <= N; ++i) {
        fac[i] = (fac[i - 1] * i) % MOD;
    }

    auto get_fac = [&](int k) -> ll {
        if (k < 0) return 0;
        return fac[k];
    };

    // Initialize BIT with all KNOWN elements
    BIT bit(N);
    for (int i = 1; i <= N; ++i) {
        if (A[i] > 0) bit.add(A[i], 1);
    }

    // unseen_sum represents sum of knowns smaller than x, for all x in S
    ll unseen_sum = 0;
    for (int x : S) {
        unseen_sum = (unseen_sum + bit.query(x - 1)) % MOD;
    }

    ll ans = get_fac(K); // The '+ 1' base across K! permutations
    ll zeros_remaining = K;

    for (int i = 1; i <= N; ++i) {
        ll weight = get_fac(N - i);
        ll term = 0;

        if (A[i] > 0) {
            // Remove the current known element from the unseen set
            bit.add(A[i], -1);
            
            // E_i: Known elements to the right that are smaller than A[i]
            ll E_i = bit.query(A[i] - 1);
            
            // U_i: Unknown elements smaller than A[i]
            auto it = lower_bound(S.begin(), S.end(), A[i]);
            ll U_i = it - S.begin();

            ll term1 = (E_i * get_fac(K)) % MOD;
            ll term2 = 0;
            if (K > 0) {
                term2 = ((U_i * zeros_remaining) % MOD * get_fac(K - 1)) % MOD;
            }

            term = (term1 + term2) % MOD;
            ans = (ans + term * weight) % MOD;

            // Maintain the rolling unseen_sum in O(log K)
            ll G = S.end() - upper_bound(S.begin(), S.end(), A[i]);
            unseen_sum = (unseen_sum - G) % MOD;
            if (unseen_sum < 0) unseen_sum += MOD;

        } else {
            // Processing an empty slot
            zeros_remaining--;

            ll term1 = 0;
            if (K > 0) {
                term1 = (unseen_sum * get_fac(K - 1)) % MOD;
            }

            ll term2 = 0;
            if (K >= 2) {
                // (zeros_remaining * (K! / 2)). 500000004 is modular inverse of 2 mod 10^9+7
                term2 = ((zeros_remaining * get_fac(K)) % MOD * 500000004) % MOD;
            }

            term = (term1 + term2) % MOD;
            ans = (ans + term * weight) % MOD;
        }
    }

    cout << ans << "\n";
    return 0;
}
