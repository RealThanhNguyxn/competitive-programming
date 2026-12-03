#include <iostream>

using namespace std;

using i128 = __int128_t;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_cases;
    if (!(cin >> test_cases)) {
        return 0;
    }
    while (test_cases--) {
        int n;
        cin >> n;
        long long m11 = 0, m22 = 0, m33 = 0;
        long long m12 = 0, m13 = 0, m23 = 0;
        for (int i = 0; i < n; ++i) {
            long long x, y, z;
            cin >> x >> y >> z;
            m11 += x * x;
            m22 += y * y;
            m33 += z * z;
            m12 += x * y;
            m13 += x * z;
            m23 += y * z;
        }

        // Effort along unit axis u is const - u^T M u, so every axis
        // is Awesome iff M is a scalar matrix. Adding balls adds
        // rank-one terms q q^T; reaching cI needs rank(cI - M)
        // balls, minimized at c = largest eigenvalue: 0, 1 or 2
        // according to that eigenvalue's multiplicity.
        int answer;
        if (m12 == 0 && m13 == 0 && m23 == 0 && m11 == m22 && m22 == m33) {
            answer = 0;
        } else {
            long long trace = m11 + m22 + m33;
            long long minors = (m11 * m22 - m12 * m12) + (m11 * m33 - m13 * m13) +
                               (m22 * m33 - m23 * m23);
            long long det = m11 * (m22 * m33 - m23 * m23) -
                            m12 * (m12 * m33 - m23 * m13) +
                            m13 * (m12 * m23 - m22 * m13);
            // Characteristic polynomial x^3 + a x^2 + b x + c.
            i128 a = -static_cast<i128>(trace);
            i128 b = minors;
            i128 c = -static_cast<i128>(det);
            i128 discriminant = a * a * b * b - 4 * b * b * b - 4 * a * a * a * c -
                                27 * c * c + 18 * a * b * c;
            if (discriminant == 0) {
                // Double root r = -(ab - 9c) / (2(a^2 - 3b)); it is
                // the largest eigenvalue iff r >= trace / 3.
                i128 p = -(a * b - 9 * c);
                i128 q = 2 * (a * a - 3 * b);
                answer = (3 * p >= static_cast<i128>(trace) * q) ? 1 : 2;
            } else {
                answer = 2;
            }
        }
        cout << answer << '\n';
    }
    return 0;
}
