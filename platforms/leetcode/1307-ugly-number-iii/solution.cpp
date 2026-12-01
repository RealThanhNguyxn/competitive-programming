class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long left = 1;
        long long right = (long long)n * min({a, b, c});

        long long ab = lcm((long long)a, b);
        long long bc = lcm((long long)b, c);
        long long ac = lcm((long long)a, c);
        long long abc = lcm(ab, (long long)c);

        while (left < right) {
            long long mid = left + (right - left) / 2;

            long long count = mid / a + mid / b + mid / c
                - mid / ab - mid / bc - mid / ac
                + mid / abc;

            if (count >= n) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }

        return (int)left;
    }

private:
    long long lcm(long long x, long long y) {
        return x / std::gcd(x, y) * y;
    }
};
