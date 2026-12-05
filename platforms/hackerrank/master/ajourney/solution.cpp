#include <bits/stdc++.h>
using namespace std;

const int LIMBS = 12;
const int DIGITS = LIMBS * 9;
const int BASE = 1000000000;

struct Mantissa {
    long long exponent10;
    int limb[LIMBS];
};

int digits_of(int value) {
    int digits = 0;
    while (value > 0) {
        ++digits;
        value /= 10;
    }
    return digits;
}

Mantissa multiply(const Mantissa &a, const Mantissa &b) {
    __int128 product[2 * LIMBS + 1] = {};
    for (int i = 0; i < LIMBS; ++i) {
        for (int j = 0; j < LIMBS; ++j) {
            product[i + j] += (__int128)a.limb[i] * b.limb[j];
        }
    }
    int digits_array[2 * LIMBS + 1] = {};
    for (int i = 0; i < 2 * LIMBS; ++i) {
        digits_array[i] = (int)(product[i] % BASE);
        product[i + 1] += product[i] / BASE;
    }
    digits_array[2 * LIMBS] = (int)product[2 * LIMBS];

    int high = 2 * LIMBS;
    while (high > 0 && digits_array[high] == 0) --high;
    int total_digits = high * 9 + digits_of(digits_array[high]);
    int shift = total_digits - DIGITS;
    int limb_shift = shift / 9;
    int digit_shift = shift % 9;
    int pow_shift = 1;
    for (int i = 0; i < digit_shift; ++i) pow_shift *= 10;
    int pow_rest = 1;
    for (int i = 0; i < 9 - digit_shift; ++i) pow_rest *= 10;

    Mantissa result;
    result.exponent10 = a.exponent10 + b.exponent10 + shift;
    for (int i = 0; i < LIMBS; ++i) {
        int source = i + limb_shift;
        long long value = 0;
        if (source <= 2 * LIMBS) value = digits_array[source] / pow_shift;
        if (digit_shift > 0 && source + 1 <= 2 * LIMBS) {
            value += (long long)(digits_array[source + 1] % pow_shift) * pow_rest;
        }
        result.limb[i] = (int)value;
    }
    return result;
}

long long first_digits(long long exponent, int k) {
    Mantissa result;
    result.exponent10 = -(DIGITS - 1);
    for (int i = 0; i < LIMBS; ++i) result.limb[i] = 0;
    result.limb[LIMBS - 1] = BASE / 10;

    Mantissa base = result;
    base.limb[LIMBS - 1] = BASE / 5;

    long long e = exponent;
    while (e > 0) {
        if (e & 1) result = multiply(result, base);
        e >>= 1;
        if (e) base = multiply(base, base);
    }

    string digits = to_string(result.limb[LIMBS - 1]);
    char buffer[16];
    for (int i = LIMBS - 2; i >= 0; --i) {
        snprintf(buffer, sizeof(buffer), "%09d", result.limb[i]);
        digits += buffer;
    }
    return stoll(digits.substr(0, k));
}

long long last_digits(long long exponent, int k) {
    long long modulus = 1;
    for (int i = 0; i < k; ++i) modulus *= 10;
    long long result = 1 % modulus;
    long long base = 2 % modulus;
    long long e = exponent;
    while (e > 0) {
        if (e & 1) result = (__int128)result * base % modulus;
        base = (__int128)base * base % modulus;
        e >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    while (test_cases--) {
        long long n;
        int k;
        cin >> n >> k;
        long long exponent = n - 1;
        long long answer = first_digits(exponent, k) + last_digits(exponent, k);
        cout << answer << '\n';
    }
    return 0;
}
