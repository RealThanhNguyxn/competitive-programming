#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1LL) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1LL;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n + 2, 0);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // next_greater[i]: first index to the right with a[idx] > a[i].
    vector<int> next_greater(n + 2, n + 1);
    vector<int> stack;
    for (int i = n; i >= 1; --i) {
        while (!stack.empty() && a[stack.back()] <= a[i]) stack.pop_back();
        next_greater[i] = stack.empty() ? n + 1 : stack.back();
        stack.push_back(i);
    }

    // prev_ge[i]: nearest index to the left with a[idx] >= a[i].
    vector<int> prev_ge(n + 2, 0);
    stack.clear();
    for (int i = 1; i <= n; ++i) {
        while (!stack.empty() && a[stack.back()] < a[i]) stack.pop_back();
        prev_ge[i] = stack.empty() ? 0 : stack.back();
        stack.push_back(i);
    }

    // Prefix counts of ascents a[i] < a[i + 1], to test non-increasing segments.
    vector<int> ascent_prefix(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        ascent_prefix[i] = ascent_prefix[i - 1] + ((i < n && a[i] < a[i + 1]) ? 1 : 0);
    }
    auto is_non_increasing = [&](int l, int r) -> bool {
        if (l >= r) return true;
        return ascent_prefix[r - 1] - ascent_prefix[l - 1] == 0;
    };

    vector<long long> factorial(n + 1), inv_factorial(n + 1);
    factorial[0] = 1;
    for (int i = 1; i <= n; ++i) factorial[i] = factorial[i - 1] * i % MOD;
    inv_factorial[n] = mod_pow(factorial[n], MOD - 2);
    for (int i = n; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % MOD;
    auto choose = [&](int nn, int kk) -> long long {
        if (kk < 0 || kk > nn) return 0;
        return factorial[nn] * inv_factorial[kk] % MOD * inv_factorial[nn - kk] % MOD;
    };
    auto catalan = [&](int k) -> long long {
        if (k <= 0) return 1;
        long long value = (choose(2 * k, k) - choose(2 * k, k + 1)) % MOD;
        return (value + MOD) % MOD;
    };

    auto key_of = [&](int l, int r) -> long long {
        return (static_cast<long long>(l) << 32) | static_cast<unsigned int>(r);
    };

    // Suffix maxima q in (l + 1, r] with q - l even, via prev_ge links from r.
    auto split_points = [&](int l, int r) -> vector<int> {
        vector<int> points;
        int x = r;
        while (x > l + 1) {
            if (((x - l) & 1) == 0) points.push_back(x);
            if (prev_ge[x] == 0) break;
            x = prev_ge[x];
        }
        return points;
    };

    // Collect every interval [l, r] that can appear as a subtree segment.
    vector<pair<int, int>> work;
    vector<pair<int, int>> intervals;
    unordered_set<long long> seen;
    work.emplace_back(1, n);
    while (!work.empty()) {
        pair<int, int> current = work.back();
        work.pop_back();
        int l = current.first;
        int r = current.second;
        long long key = key_of(l, r);
        if (seen.find(key) != seen.end()) continue;
        seen.insert(key);
        intervals.push_back(current);
        if (l == r) continue;
        if (next_greater[l] <= r) continue;
        if (is_non_increasing(l, r)) continue;
        int p = next_greater[l + 1];
        if (p <= r) {
            // The split is forced: the right subtree starts at p.
            if (((p - l) & 1) == 0 && next_greater[p] > r) {
                work.emplace_back(l + 1, p - 1);
                work.emplace_back(p, r);
            }
        } else {
            vector<int> points = split_points(l, r);
            for (int q : points) {
                work.emplace_back(l + 1, q - 1);
                work.emplace_back(q, r);
            }
        }
    }

    sort(intervals.begin(), intervals.end(), [](const pair<int, int> &x, const pair<int, int> &y) {
        return (x.second - x.first) < (y.second - y.first);
    });

    unordered_map<long long, long long> ways;
    ways.reserve(intervals.size() * 2 + 1);
    for (size_t idx = 0; idx < intervals.size(); ++idx) {
        int l = intervals[idx].first;
        int r = intervals[idx].second;
        long long value = 0;
        if (l == r) {
            value = 1;
        } else if (next_greater[l] <= r) {
            value = 0;
        } else if (is_non_increasing(l, r)) {
            value = catalan((r - l) / 2);
        } else {
            int p = next_greater[l + 1];
            if (p <= r) {
                if (((p - l) & 1) == 0 && next_greater[p] > r) {
                    value = ways[key_of(l + 1, p - 1)] * ways[key_of(p, r)] % MOD;
                }
            } else {
                vector<int> points = split_points(l, r);
                for (int q : points) {
                    value = (value + ways[key_of(l + 1, q - 1)] * ways[key_of(q, r)]) % MOD;
                }
            }
        }
        ways[key_of(l, r)] = value;
    }

    cout << ways[key_of(1, n)] % MOD << '\n';
    return 0;
}
