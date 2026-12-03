#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exponent) {
    long long result = 1;
    base %= MOD;
    if (base < 0) {
        base += MOD;
    }
    while (exponent > 0) {
        if (exponent & 1LL) {
            result = result * base % MOD;
        }
        base = base * base % MOD;
        exponent >>= 1LL;
    }
    return result;
}

long long rational_mod(const string& text) {
    size_t slash = text.find('/');
    long long numerator = stoll(text.substr(0, slash));
    long long denominator = stoll(text.substr(slash + 1));
    long long value = (numerator % MOD + MOD) % MOD;
    return value * mod_pow(denominator % MOD, MOD - 2) % MOD;
}

struct Gauss {
    long long re = 0;
    long long im = 0;
};

Gauss add_gauss(const Gauss& a, const Gauss& b) {
    return {(a.re + b.re) % MOD, (a.im + b.im) % MOD};
}

Gauss mul_gauss(const Gauss& a, const Gauss& b) {
    long long re = (a.re * b.re - a.im * b.im) % MOD;
    long long im = (a.re * b.im + a.im * b.re) % MOD;
    if (re < 0) {
        re += MOD;
    }
    return {re, im};
}

Gauss conj_gauss(const Gauss& a) {
    return {a.re, (MOD - a.im) % MOD};
}

// Transformation z -> (a*w + b) / (c*w + d), where w is z or conj(z).
struct Transform {
    Gauss a{1, 0};
    Gauss b{0, 0};
    Gauss c{0, 0};
    Gauss d{1, 0};
    bool conjugated = false;
};

Transform compose(const Transform& second, const Transform& first) {
    Gauss a1 = second.conjugated ? conj_gauss(first.a) : first.a;
    Gauss b1 = second.conjugated ? conj_gauss(first.b) : first.b;
    Gauss c1 = second.conjugated ? conj_gauss(first.c) : first.c;
    Gauss d1 = second.conjugated ? conj_gauss(first.d) : first.d;
    Transform result;
    result.a = add_gauss(mul_gauss(second.a, a1), mul_gauss(second.b, c1));
    result.b = add_gauss(mul_gauss(second.a, b1), mul_gauss(second.b, d1));
    result.c = add_gauss(mul_gauss(second.c, a1), mul_gauss(second.d, c1));
    result.d = add_gauss(mul_gauss(second.c, b1), mul_gauss(second.d, d1));
    result.conjugated = second.conjugated ^ first.conjugated;
    return result;
}

Transform transform_power(const Transform& base, long long exponent) {
    Transform result;
    Transform current = base;
    while (exponent > 0) {
        if (exponent & 1LL) {
            result = compose(current, result);
        }
        current = compose(current, current);
        exponent >>= 1LL;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_count;
    if (!(cin >> test_count)) {
        return 0;
    }
    for (int tc = 0; tc < test_count; ++tc) {
        int n;
        long long k;
        string x_text;
        string y_text;
        cin >> n >> k >> x_text >> y_text;
        Gauss start{rational_mod(x_text), rational_mod(y_text)};

        Transform sequence;
        for (int i = 0; i < n; ++i) {
            char operation;
            cin >> operation;
            Transform step;
            if (operation == 'S') {
                string c_text;
                cin >> c_text;
                step.a = {rational_mod(c_text), 0};
            } else if (operation == 'T') {
                string a_text;
                string b_text;
                cin >> a_text >> b_text;
                step.b = {rational_mod(a_text), rational_mod(b_text)};
            } else if (operation == 'R') {
                string a_text;
                string b_text;
                cin >> a_text >> b_text;
                long long a_value = rational_mod(a_text);
                long long b_value = rational_mod(b_text);
                step.a = {a_value, (MOD - b_value) % MOD};
            } else if (operation == 'F') {
                char axis;
                cin >> axis;
                step.conjugated = true;
                if (axis == 'Y') {
                    step.a = {MOD - 1, 0};
                }
            } else if (operation == 'I') {
                step.a = {0, 0};
                step.b = {1, 0};
                step.c = {1, 0};
                step.d = {0, 0};
                step.conjugated = true;
            }
            sequence = compose(step, sequence);
        }

        Transform total = transform_power(sequence, k);
        Gauss w = total.conjugated ? conj_gauss(start) : start;
        Gauss numerator = add_gauss(mul_gauss(total.a, w), total.b);
        Gauss denominator = add_gauss(mul_gauss(total.c, w), total.d);
        if (denominator.re == 0 && denominator.im == 0) {
            cout << "WONDERLAND\n";
            continue;
        }
        long long norm = (denominator.re * denominator.re + denominator.im * denominator.im) % MOD;
        long long inv_norm = mod_pow(norm, MOD - 2);
        long long x_value = (numerator.re * denominator.re + numerator.im * denominator.im) % MOD * inv_norm % MOD;
        long long y_value = (numerator.im * denominator.re - numerator.re * denominator.im) % MOD;
        if (y_value < 0) {
            y_value += MOD;
        }
        y_value = y_value * inv_norm % MOD;
        cout << x_value << ' ' << y_value << '\n';
    }
    return 0;
}
