#include <iostream>
#include <numeric>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        long long n, m;
        cin >> n >> m;

        long long r = n - 1;
        long long c = m - 1;
        long long g = gcd(r, c);
        long long a = r / g;
        long long b = c / g;

        long long steps = 2 * a * c;
        long long cells = (r - a) * b + (a + 1) * (b + 1) / 2;

        cout << steps << ' ' << cells << '\n';
    }

    return 0;
}
