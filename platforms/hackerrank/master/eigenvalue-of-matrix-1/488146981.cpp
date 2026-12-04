#include <bits/stdc++.h>
using namespace std;

long long det3(const long long a[3][3]) {
    return a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1])
         - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0])
         + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A[3][3] = {{1, -3, 3}, {3, -5, 3}, {6, -6, 4}};
    long long tr = A[0][0] + A[1][1] + A[2][2];
    long long m = (A[0][0] * A[1][1] - A[0][1] * A[1][0])
                + (A[0][0] * A[2][2] - A[0][2] * A[2][0])
                + (A[1][1] * A[2][2] - A[1][2] * A[2][1]);
    long long dt = det3(A);
    // characteristic polynomial: lambda^3 - tr lambda^2 + m lambda - dt
    auto p = [&](long long x) { return x * x * x - tr * x * x + m * x - dt; };
    long long r = 0;
    bool found = false;
    for (long long x = -1000; x <= 1000; x++) {
        if (p(x) == 0) { r = x; found = true; break; }
    }
    vector<long long> roots;
    if (found) {
        roots.push_back(r);
        long long u = r - tr;          // quadratic lambda^2 + u lambda + v
        long long v = m + r * u;
        long long disc = u * u - 4 * v;
        long long s = llround(sqrt((long double)disc));
        roots.push_back((-u - s) / 2);
        roots.push_back((-u + s) / 2);
    }
    sort(roots.begin(), roots.end());
    cout << roots.front() << "\n" << roots.back() << "\n";
    return 0;
}
