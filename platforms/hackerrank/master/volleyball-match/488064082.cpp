#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exponent) {
    long long result = 1;
    while (exponent > 0) {
        if (exponent & 1) result = result * base % MOD;
        base = base * base % MOD;
        exponent >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long A, B;
    if (!(cin >> A >> B)) return 0;
    long long winner = max(A, B);
    long long loser = min(A, B);

    long long choose[49][49] = {};
    for (int i = 0; i <= 48; ++i) {
        choose[i][0] = choose[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            choose[i][j] = (choose[i - 1][j - 1] + choose[i - 1][j]) % MOD;
        }
    }

    long long answer = 0;
    if (winner >= 25 && loser < 24 && winner == 25) {
        answer = choose[24 + (int)loser][(int)loser];
    } else if (loser >= 24 && winner - loser == 2) {
        answer = choose[48][24] * mod_pow(2, loser - 24) % MOD;
    }
    cout << answer << '\n';
    return 0;
}
