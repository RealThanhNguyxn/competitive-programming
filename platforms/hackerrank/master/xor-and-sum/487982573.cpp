#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'xorAndSum' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING a
 *  2. STRING b
 */

int xorAndSum(string a, string b) {
    const long long MOD = 1000000007;
    const int SHIFTS = 314160;
    int lenA = (int)a.size();
    int lenB = (int)b.size();
    int maxBit = max(lenA, lenB + SHIFTS);
    vector<long long> pow2(maxBit + 1, 1);
    for (int i = 1; i <= maxBit; i++) {
        pow2[i] = pow2[i - 1] * 2 % MOD;
    }
    auto bitB = [&](int j) -> int {
        if (j < 0 || j >= lenB) {
            return 0;
        }
        return b[lenB - 1 - j] - '0';
    };
    long long answer = 0;
    int windowOnes = 0;
    for (int p = 0; p <= maxBit; p++) {
        windowOnes += bitB(p);
        windowOnes -= bitB(p - SHIFTS);
        int bitA = (p < lenA) ? (a[lenA - 1 - p] - '0') : 0;
        long long count = bitA ? (SHIFTS - windowOnes) : windowOnes;
        answer = (answer + count * pow2[p]) % MOD;
    }
    return (int)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string a;
    getline(cin, a);

    string b;
    getline(cin, b);

    int result = xorAndSum(a, b);

    fout << result << "\n";

    fout.close();

    return 0;
}
