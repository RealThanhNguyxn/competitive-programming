#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const int MAX_LEN = 101;
const int MAX_E2 = 59;
const int MAX_E3 = 37;

long long binom[MAX_LEN + 1][MAX_LEN + 1];
long long ways23[MAX_LEN + 1][MAX_E2 + 1][MAX_E3 + 1];

int digit_e2[10] = {0, 0, 1, 0, 2, 0, 1, 0, 3, 0};
int digit_e3[10] = {0, 0, 0, 1, 0, 0, 1, 0, 0, 2};
int digit_e5[10] = {0, 0, 0, 0, 0, 1, 0, 0, 0, 0};
int digit_e7[10] = {0, 0, 0, 0, 0, 0, 0, 1, 0, 0};

void precompute() {
    for (int n = 0; n <= MAX_LEN; ++n) {
        binom[n][0] = binom[n][n] = 1;
        for (int k = 1; k < n; ++k) {
            binom[n][k] = (binom[n - 1][k - 1] + binom[n - 1][k]) % MOD;
        }
    }
    // ways23[s][a][b]: strings of length s over digits {1,2,3,4,6,8,9}
    // whose product is 2^a * 3^b.
    ways23[0][0][0] = 1;
    const int digits[] = {1, 2, 3, 4, 6, 8, 9};
    for (int s = 0; s < MAX_LEN; ++s) {
        for (int a = 0; a <= MAX_E2; ++a) {
            for (int b = 0; b <= MAX_E3; ++b) {
                long long current = ways23[s][a][b];
                if (current == 0) continue;
                for (int d : digits) {
                    int na = a + digit_e2[d];
                    int nb = b + digit_e3[d];
                    if (na > MAX_E2 || nb > MAX_E3) continue;
                    ways23[s + 1][na][nb] = (ways23[s + 1][na][nb] + current) % MOD;
                }
            }
        }
    }
}

// Fill r started positions (digits 1..9) needing exponents (na, nb, nc, nd).
long long free_started(int r, int na, int nb, int nc, int nd) {
    if (nc + nd > r) return 0;
    if (na > MAX_E2 || nb > MAX_E3) return 0;
    return binom[r][nc] * binom[r - nc][nd] % MOD * ways23[r - nc - nd][na][nb] % MOD;
}

// Fill r positions with leading zeros allowed; the number must have >= 1 digit.
long long free_not_started(int r, int na, int nb, int nc, int nd) {
    long long total = 0;
    for (int s = 0; s + nc + nd <= r; ++s) {
        int length = s + nc + nd;
        if (length == 0) continue;  // the number 0 has digit product 0
        total = (total + binom[length][nc] * binom[length - nc][nd] % MOD *
                          ways23[s][na][nb]) % MOD;
    }
    return total;
}

// Count X in [1, bound] whose digit product has exponents (ta, tb, tc, td).
long long count_upto(const string &bound, int ta, int tb, int tc, int td) {
    int len = (int)bound.size();
    long long answer = 0;
    bool started = false;
    int a = 0, b = 0, c = 0, d = 0;
    for (int pos = 0; pos < len; ++pos) {
        int cur = bound[pos] - '0';
        int remaining = len - pos - 1;
        for (int dgt = 0; dgt < cur; ++dgt) {
            if (!started && dgt == 0) {
                answer = (answer + free_not_started(remaining, ta, tb, tc, td)) % MOD;
                continue;
            }
            if (started && dgt == 0) continue;  // a zero digit makes the product 0
            int na = a + digit_e2[dgt];
            int nb = b + digit_e3[dgt];
            int nc = c + digit_e5[dgt];
            int nd = d + digit_e7[dgt];
            if (na > ta || nb > tb || nc > tc || nd > td) continue;
            answer = (answer + free_started(remaining, ta - na, tb - nb, tc - nc, td - nd)) % MOD;
        }
        if (!started && cur == 0) continue;
        if (started && cur == 0) return answer;  // bound itself has product 0
        started = true;
        a += digit_e2[cur];
        b += digit_e3[cur];
        c += digit_e5[cur];
        d += digit_e7[cur];
        if (a > ta || b > tb || c > tc || d > td) return answer;
    }
    if (started && a == ta && b == tb && c == tc && d == td) {
        answer = (answer + 1) % MOD;
    }
    return answer;
}

string subtract_one(string value) {
    int i = (int)value.size() - 1;
    while (i >= 0 && value[i] == '0') {
        value[i] = '9';
        --i;
    }
    if (i >= 0) value[i]--;
    int first = 0;
    while (first + 1 < (int)value.size() && value[first] == '0') ++first;
    return value.substr(first);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    precompute();
    int test_cases;
    if (!(cin >> test_cases)) return 0;
    for (int tc = 1; tc <= test_cases; ++tc) {
        string A, B;
        long long K;
        cin >> A >> B >> K;
        long long rest = K;
        int ta = 0, tb = 0, tcc = 0, td = 0;
        while (rest % 2 == 0) { rest /= 2; ++ta; }
        while (rest % 3 == 0) { rest /= 3; ++tb; }
        while (rest % 5 == 0) { rest /= 5; ++tcc; }
        while (rest % 7 == 0) { rest /= 7; ++td; }
        long long answer = 0;
        if (rest == 1) {
            long long up_to_b = count_upto(B, ta, tb, tcc, td);
            long long up_to_a = count_upto(subtract_one(A), ta, tb, tcc, td);
            answer = (up_to_b - up_to_a + MOD) % MOD;
        }
        cout << "Case " << tc << ": " << answer << '\n';
    }
    return 0;
}
