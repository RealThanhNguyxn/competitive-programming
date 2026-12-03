#include <bits/stdc++.h>

using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    while (exp > 0) {
        if (exp & 1LL) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1LL;
    }
    return result;
}

// Complete the solve function below.
int solve(vector<long> a) {
    // The sum over non-empty sublists of 2^(sublist sum)
    // equals prod(1 + 2^a_i) - 1.
    long long product = 1;
    for (long value : a) {
        product = product * (1 + mod_pow(2, value)) % MOD;
    }
    return (int)((product - 1 + MOD) % MOD);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    int a_count;
    cin >> a_count;

    vector<long> a(a_count);
    for (int a_itr = 0; a_itr < a_count; a_itr++) {
        cin >> a[a_itr];
    }

    int result = solve(a);

    fout << result << "\n";

    fout.close();

    return 0;
}
