#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;

i128 to128(const string& s) {
    i128 x = 0;
    for (char ch : s) x = x * 10 + (ch - '0');
    return x;
}

void print128(i128 x) {
    if (x == 0) {
        cout << 0;
        return;
    }

    string s;
    while (x > 0) {
        s.push_back(char('0' + x % 10));
        x /= 10;
    }

    reverse(s.begin(), s.end());
    cout << s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        string a;
        int n;
        cin >> a >> n;

        vector<int> d(n);
        for (int &x : d) cin >> x;

        i128 A = to128(a);
        i128 ans = (i128)1 << 120;

        int L = a.size();
        int mn = d.front();
        int mx = d.back();

        auto valid_first = [&](int x, int len) {
            return len == 1 || x != 0;
        };

        auto add = [&](const string& s) {
            if (s.empty()) return;
            i128 B = to128(s);
            ans = min(ans, A > B ? A - B : B - A);
        };

        auto min_number_len = [&](int len) -> string {
            if (len == 1) return string(1, char('0' + mn));

            int first = -1;
            for (int x : d) {
                if (x != 0) {
                    first = x;
                    break;
                }
            }

            if (first == -1) return "";

            string res;
            res.push_back(char('0' + first));
            for (int i = 1; i < len; i++) {
                res.push_back(char('0' + mn));
            }

            return res;
        };

        auto max_number_len = [&](int len) -> string {
            if (len == 1) return string(1, char('0' + mx));

            int first = -1;
            for (int i = n - 1; i >= 0; i--) {
                if (d[i] != 0) {
                    first = d[i];
                    break;
                }
            }

            if (first == -1) return "";

            string res;
            res.push_back(char('0' + first));
            for (int i = 1; i < len; i++) {
                res.push_back(char('0' + mx));
            }

            return res;
        };

        auto largest_le = [&](const string& s) -> string {
            int len = s.size();
            string res;

            auto best_le = [&](int pos, int lim) {
                int best = -1;
                for (int x : d) {
                    if (pos == 0 && !valid_first(x, len)) continue;
                    if (x <= lim) best = x;
                }
                return best;
            };

            auto best_lt = [&](int pos, int lim) {
                int best = -1;
                for (int x : d) {
                    if (pos == 0 && !valid_first(x, len)) continue;
                    if (x < lim) best = x;
                }
                return best;
            };

            for (int i = 0; i < len; i++) {
                int cur = s[i] - '0';
                int x = best_le(i, cur);

                if (x == -1) {
                    for (int j = i - 1; j >= 0; j--) {
                        int y = best_lt(j, res[j] - '0');

                        if (y != -1) {
                            res[j] = char('0' + y);
                            res.resize(j + 1);

                            while ((int)res.size() < len) {
                                res.push_back(char('0' + mx));
                            }

                            return res;
                        }
                    }

                    return "";
                }

                res.push_back(char('0' + x));

                if (x < cur) {
                    while ((int)res.size() < len) {
                        res.push_back(char('0' + mx));
                    }

                    return res;
                }
            }

            return res;
        };

        auto smallest_ge = [&](const string& s) -> string {
            int len = s.size();
            string res;

            auto best_ge = [&](int pos, int lim) {
                int best = 10;
                for (int x : d) {
                    if (pos == 0 && !valid_first(x, len)) continue;
                    if (x >= lim) best = min(best, x);
                }
                return best == 10 ? -1 : best;
            };

            auto best_gt = [&](int pos, int lim) {
                int best = 10;
                for (int x : d) {
                    if (pos == 0 && !valid_first(x, len)) continue;
                    if (x > lim) best = min(best, x);
                }
                return best == 10 ? -1 : best;
            };

            for (int i = 0; i < len; i++) {
                int cur = s[i] - '0';
                int x = best_ge(i, cur);

                if (x == -1) {
                    for (int j = i - 1; j >= 0; j--) {
                        int y = best_gt(j, res[j] - '0');

                        if (y != -1) {
                            res[j] = char('0' + y);
                            res.resize(j + 1);

                            while ((int)res.size() < len) {
                                res.push_back(char('0' + mn));
                            }

                            return res;
                        }
                    }

                    return "";
                }

                res.push_back(char('0' + x));

                if (x > cur) {
                    while ((int)res.size() < len) {
                        res.push_back(char('0' + mn));
                    }

                    return res;
                }
            }

            return res;
        };

        for (int len = 1; len < L; len++) {
            add(max_number_len(len));
        }

        add(largest_le(a));
        add(smallest_ge(a));
        add(min_number_len(L + 1));

        print128(ans);
        cout << '\n';
    }

    return 0;
}