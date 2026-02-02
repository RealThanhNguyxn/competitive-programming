#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long p;
    cin >> n >> p;

    vector<long long> a(n);
    long long sumA = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sumA += a[i];
    }

    long long q = (p - 1) / sumA;
    long long rem = p - q * sumA; // 1..sumA

    vector<long long> b(2 * n);
    for (int i = 0; i < 2 * n; i++) b[i] = a[i % n];

    long long bestLen = (long long)4e18;
    int bestStart = 0;

    long long curSum = 0;
    int r = 0;

    for (int i = 0; i < n; i++) {
        if (r < i) {
            r = i;
            curSum = 0;
        }
        while (r < i + n && curSum < rem) {
            curSum += b[r];
            r++;
        }
        // now curSum >= rem (guaranteed because sum of any n consecutive = sumA >= rem)
        long long len = r - i;
        if (len < bestLen) {
            bestLen = len;
            bestStart = i;
        }
        curSum -= b[i];
    }

    long long totalSongs = q * (long long)n + bestLen;
    cout << (bestStart + 1) << " " << totalSongs << "\n";
    return 0;
}
