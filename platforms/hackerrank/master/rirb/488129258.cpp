#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

int64 sumPop(int64 N) {
    if (N <= 0) return 0;
    int64 total = 0;
    int64 n1 = N + 1;
    for (int i = 0; i < 60; i++) {
        int64 half = int64(1) << i;
        int64 block = half << 1;
        total += (n1 / block) * half;
        int64 rem = n1 % block;
        if (rem > half) total += rem - half;
        if (half > N) break;
    }
    return total;
}

int64 lcmUpTo(int n) {
    int64 l = 1;
    for (int i = 2; i <= n; i++) l = std::lcm(l, (int64)i);
    return l;
}

i128 sumRatioNum(int64 N, int64 Lcm) {
    if (N <= 0) return 0;
    i128 total = 0;
    for (int L = 1; L <= 60; L++) {
        int64 lo = int64(1) << (L - 1);
        if (lo > N) break;
        int64 hi = min(N, (int64(1) << L) - 1);
        int64 seg = sumPop(hi) - sumPop(lo - 1);
        total += (i128)seg * (Lcm / L);
        if (hi == N) break;
    }
    return total;
}

string rounded5(i128 num, i128 den) {
    i128 scaledNum = num * 100000;
    i128 q = scaledNum / den;
    i128 r = scaledNum % den;
    if (2 * r >= den) q += 1;
    int64 ip = (int64)(q / 100000);
    int64 fp = (int64)(q % 100000);
    string s = to_string(ip) + ".";
    string f = to_string(fp);
    s += string(5 - (int)f.size(), '0') + f;
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    int64 Lcm = lcmUpTo(34);
    while (T--) {
        int64 A, B;
        cin >> A >> B;
        int64 cnt = B - A + 1;
        i128 probNum = sumRatioNum(B, Lcm) - sumRatioNum(A - 1, Lcm);
        i128 probDen = (i128)Lcm * cnt;
        i128 expNum = (i128)(sumPop(B) - sumPop(A - 1));
        cout << rounded5(probNum, probDen) << ' ' << rounded5(expNum, (i128)cnt) << "\n";
    }
    return 0;
}
