#include <bits/stdc++.h>
using namespace std;

// ---------- minimal signed big integer (base 1e9) ----------
struct BigInt {
    static const uint32_t BASE = 1000000000u;
    vector<uint32_t> d; // little-endian magnitude, no trailing zeros; empty = 0
    int sign = 0;       // -1, 0, 1
    BigInt() = default;
    BigInt(long long v) { *this = fromLL(v); }
    static BigInt fromLL(long long v) {
        BigInt r;
        if (v == 0) return r;
        r.sign = v > 0 ? 1 : -1;
        unsigned long long x = v > 0 ? (unsigned long long)v : (unsigned long long)(-v);
        while (x) { r.d.push_back((uint32_t)(x % BASE)); x /= BASE; }
        return r;
    }
    void trim() {
        while (!d.empty() && d.back() == 0) d.pop_back();
        if (d.empty()) sign = 0;
    }
    static int cmpMag(const BigInt& a, const BigInt& b) {
        if (a.d.size() != b.d.size()) return a.d.size() < b.d.size() ? -1 : 1;
        for (int i = (int)a.d.size() - 1; i >= 0; i--) {
            if (a.d[i] != b.d[i]) return a.d[i] < b.d[i] ? -1 : 1;
        }
        return 0;
    }
    static BigInt addMag(const BigInt& a, const BigInt& b) {
        BigInt r;
        r.sign = 1;
        uint64_t carry = 0;
        size_t n = max(a.d.size(), b.d.size());
        for (size_t i = 0; i < n; i++) {
            uint64_t cur = carry + (i < a.d.size() ? a.d[i] : 0) + (i < b.d.size() ? b.d[i] : 0);
            r.d.push_back((uint32_t)(cur % BASE));
            carry = cur / BASE;
        }
        if (carry) r.d.push_back((uint32_t)carry);
        r.trim();
        return r;
    }
    static BigInt subMag(const BigInt& a, const BigInt& b) { // requires |a| >= |b|
        BigInt r;
        r.sign = 1;
        int64_t borrow = 0;
        for (size_t i = 0; i < a.d.size(); i++) {
            int64_t cur = (int64_t)a.d[i] - borrow - (i < b.d.size() ? (int64_t)b.d[i] : 0);
            if (cur < 0) { cur += BASE; borrow = 1; } else borrow = 0;
            r.d.push_back((uint32_t)cur);
        }
        r.trim();
        return r;
    }
    BigInt operator+(const BigInt& o) const {
        if (sign == 0) return o;
        if (o.sign == 0) return *this;
        if (sign == o.sign) {
            BigInt r = addMag(*this, o);
            r.sign = sign;
            r.trim();
            return r;
        }
        int c = cmpMag(*this, o);
        if (c == 0) return BigInt();
        if (c > 0) {
            BigInt r = subMag(*this, o);
            r.sign = sign;
            r.trim();
            return r;
        }
        BigInt r = subMag(o, *this);
        r.sign = o.sign;
        r.trim();
        return r;
    }
    BigInt operator*(const BigInt& o) const {
        if (sign == 0 || o.sign == 0) return BigInt();
        BigInt r;
        r.sign = sign * o.sign;
        r.d.assign(d.size() + o.d.size(), 0);
        for (size_t i = 0; i < d.size(); i++) {
            uint64_t carry = 0;
            for (size_t j = 0; j < o.d.size(); j++) {
                uint64_t cur = r.d[i + j] + carry + (uint64_t)d[i] * o.d[j];
                r.d[i + j] = (uint32_t)(cur % BASE);
                carry = cur / BASE;
            }
            size_t k = i + o.d.size();
            while (carry) {
                uint64_t cur = r.d[k] + carry;
                r.d[k] = (uint32_t)(cur % BASE);
                carry = cur / BASE;
                k++;
            }
        }
        r.trim();
        return r;
    }
    BigInt mulSmall(uint32_t m) const {
        if (sign == 0 || m == 0) return BigInt();
        BigInt r;
        r.sign = sign;
        uint64_t carry = 0;
        for (uint32_t x : d) {
            uint64_t cur = carry + (uint64_t)x * m;
            r.d.push_back((uint32_t)(cur % BASE));
            carry = cur / BASE;
        }
        while (carry) { r.d.push_back((uint32_t)(carry % BASE)); carry /= BASE; }
        r.trim();
        return r;
    }
    // magnitude divmod: returns {quotient, remainder} for |a| / |b|, b != 0
    static pair<BigInt, BigInt> divmodMag(const BigInt& a, const BigInt& b) {
        if (cmpMag(a, b) < 0) return {BigInt(), a};
        BigInt q;
        q.sign = 1;
        q.d.assign(a.d.size(), 0);
        BigInt rem;
        rem.sign = 1;
        for (int i = (int)a.d.size() - 1; i >= 0; i--) {
            // rem = rem * BASE + a.d[i]
            rem.d.insert(rem.d.begin(), a.d[i]);
            rem.sign = 1;
            rem.trim();
            if (rem.sign == 0) rem.sign = 1;
            // binary search digit
            uint32_t lo = 0, hi = BASE - 1, best = 0;
            while (lo <= hi) {
                uint32_t mid = lo + (hi - lo) / 2;
                BigInt prod = b.mulSmall(mid);
                prod.sign = 1;
                if (cmpMag(prod, rem) <= 0) { best = mid; lo = mid + 1; }
                else { if (mid == 0) break; hi = mid - 1; }
            }
            q.d[i] = best;
            if (best) {
                BigInt prod = b.mulSmall(best);
                prod.sign = 1;
                rem = subMag(rem, prod);
                if (rem.sign == 0) rem.sign = 1;
            }
        }
        q.trim();
        rem.trim();
        return {q, rem};
    }
    BigInt operator%(const BigInt& o) const {
        auto qr = divmodMag(*this, o);
        BigInt r = qr.second;
        if (r.sign != 0) r.sign = sign;
        return r;
    }
    BigInt operator/(const BigInt& o) const {
        auto qr = divmodMag(*this, o);
        BigInt q = qr.first;
        if (q.sign != 0) q.sign = sign * o.sign;
        return q;
    }
    string toString() const {
        if (sign == 0) return "0";
        string s = sign < 0 ? "-" : "";
        s += to_string(d.back());
        char buf[16];
        for (int i = (int)d.size() - 2; i >= 0; i--) {
            snprintf(buf, sizeof(buf), "%09u", d[i]);
            s += buf;
        }
        return s;
    }
};

BigInt bgcd(BigInt a, BigInt b) {
    a.sign = a.sign == 0 ? 0 : 1;
    b.sign = b.sign == 0 ? 0 : 1;
    while (b.sign != 0) {
        BigInt r = a % b;
        a = b;
        b = r;
    }
    return a;
}

struct Fraction {
    BigInt num, den; // den > 0, reduced
    Fraction() : num(0), den(1) {}
    Fraction(BigInt n, BigInt d) { *this = make(n, d); }
    static Fraction make(BigInt n, BigInt d) {
        Fraction f;
        if (d.sign < 0) { n.sign = -n.sign; d.sign = 1; }
        BigInt g = bgcd(n, d);
        if (!(g.d.size() == 1 && g.d[0] == 1)) {
            n = n / g;
            d = d / g;
        }
        f.num = n; f.den = d;
        return f;
    }
    Fraction operator+(const Fraction& o) const {
        return make(num * o.den + o.num * den, den * o.den);
    }
    Fraction operator*(const Fraction& o) const {
        return make(num * o.num, den * o.den);
    }
    Fraction operator*(const BigInt& v) const {
        return make(num * v, den);
    }
};

BigInt binomSmall(BigInt n, int k) {
    if (k < 0) return BigInt(0);
    if (BigInt::cmpMag(n, BigInt(k)) < 0 || n.sign <= 0) return BigInt(0);
    BigInt res(1);
    for (int i = 1; i <= k; i++) {
        BigInt term = n + BigInt(-(long long)(k - i));
        res = res * term;
        res = res / BigInt(i);
    }
    return res;
}

// Probability that all positions in one cluster (given by internal gaps of 1s and 2s)
// are extrema in a random permutation. Involved positions: span + 3.
Fraction clusterProb(const vector<int>& gaps) {
    vector<int> tpos;
    int cur = 1;
    tpos.push_back(cur);
    for (int g : gaps) { cur += g; tpos.push_back(cur); }
    int m = cur + 2;
    vector<int> isT(m, 0);
    for (int t : tpos) isT[t] = 1;
    int FULL = 1 << m;
    vector<long long> dp(FULL, 0);
    dp[0] = 1;
    for (int mask = 0; mask < FULL; mask++) {
        if (dp[mask] == 0) continue;
        for (int v = 0; v < m; v++) {
            if (mask & (1 << v)) continue;
            if (isT[v]) {
                bool inL = (mask & (1 << (v - 1))) != 0;
                bool inR = (mask & (1 << (v + 1))) != 0;
                if (inL != inR) continue;
            }
            dp[mask | (1 << v)] += dp[mask];
        }
    }
    long long fact = 1;
    for (int i = 2; i <= m; i++) fact *= i;
    return Fraction(BigInt(dp[FULL - 1]), BigInt(fact));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long K, N;
    if (!(cin >> K >> N)) return 0;
    long long S2[6][6] = {};
    S2[0][0] = 1;
    for (int i = 1; i <= 5; i++)
        for (int j = 1; j <= i; j++)
            S2[i][j] = S2[i - 1][j - 1] + j * S2[i - 1][j];
    long long fact[6] = {1, 1, 2, 6, 24, 120};
    Fraction answer;
    for (int j = 1; j <= K; j++) {
        vector<int> gaps(max(0, j - 1), 1);
        function<void(int)> gen = [&](int idx) {
            if (idx == j - 1) {
                long long F = 0;
                int r = 0;
                for (int g : gaps) { F += g; if (g == 3) r++; }
                BigInt cnt = binomSmall(BigInt(N) + BigInt(-F + r - 2), r + 1);
                if (cnt.sign == 0) return;
                Fraction prob(BigInt(1), BigInt(1));
                vector<int> cgaps;
                for (int s = 0; s <= j - 1; s++) {
                    if (s == j - 1 || gaps[s] == 3) {
                        prob = prob * clusterProb(cgaps);
                        cgaps.clear();
                    } else {
                        cgaps.push_back(gaps[s]);
                    }
                }
                Fraction term = prob * cnt * BigInt(fact[j]) * BigInt(S2[K][j]);
                answer = answer + term;
                return;
            }
            for (int g = 1; g <= 3; g++) {
                gaps[idx] = g;
                gen(idx + 1);
            }
        };
        gen(0);
    }
    cout << answer.num.toString() << " / " << answer.den.toString() << "\n";
    return 0;
}
