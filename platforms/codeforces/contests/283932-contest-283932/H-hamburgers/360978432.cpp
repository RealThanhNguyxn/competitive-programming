#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string recipe;
    cin >> recipe;

    long long nb, ns, nc;
    cin >> nb >> ns >> nc;

    long long pb, ps, pc;
    cin >> pb >> ps >> pc;

    long long r;
    cin >> r;

    long long needB = 0, needS = 0, needC = 0;
    for (char ch : recipe) {
        if (ch == 'B') needB++;
        else if (ch == 'S') needS++;
        else if (ch == 'C') needC++;
    }

    auto can = [&](long long x) -> bool {
        long long buyB = max(0LL, needB * x - nb);
        long long buyS = max(0LL, needS * x - ns);
        long long buyC = max(0LL, needC * x - nc);

        long long cost = buyB * pb + buyS * ps + buyC * pc;
        return cost <= r;
    };

    long long lo = 0, hi = 1;
    while (can(hi)) hi <<= 1;           // find an upper bound that is NOT feasible

    while (lo + 1 < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (can(mid)) lo = mid;
        else hi = mid;
    }

    cout << lo << "\n";
    return 0;
}
