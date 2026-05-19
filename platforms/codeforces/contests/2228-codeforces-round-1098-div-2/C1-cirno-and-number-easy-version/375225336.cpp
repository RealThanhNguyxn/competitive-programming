#include <bits/stdc++.h>
using namespace std;

__int128 parse128(const string& s) {
    __int128 res = 0;
    for (char c : s) {
        res = res * 10 + (c - '0');
    }
    return res;
}

void solve() {
    long long a_in;
    int n;
    if (!(cin >> a_in >> n)) return;
    vector<int> d(n);
    for (int i = 0; i < n; ++i) {
        cin >> d[i];
    }
    sort(d.begin(), d.end());
    int d1 = d[0], d2 = d[1];

    string A = to_string(a_in);
    int L = A.length();

    set<__int128> candidates;

    // 0 is a candidate if it is in d
    if (d1 == 0 || d2 == 0) {
        candidates.insert(0);
    }

    // Largest of length L - 1
    if (L - 1 >= 1) {
        string s(L - 1, '0' + d2);
        candidates.insert(parse128(s));
    }

    // Prefixes for b <= a
    bool valid_prefix = true;
    for (int i = 0; i < L; ++i) {
        if (!valid_prefix) break;
        int cur = A[i] - '0';
        int x = -1;
        if (d2 < cur) x = d2;
        else if (d1 < cur) x = d1;
        
        if (x != -1) {
            if (i == 0 && x == 0 && L > 1) {
                // first digit of L-digit number cannot be 0
            } else {
                string cand = A.substr(0, i) + to_string(x) + string(L - 1 - i, '0' + d2);
                candidates.insert(parse128(cand));
            }
        }
        if (cur != d1 && cur != d2) {
            valid_prefix = false;
        }
    }
    if (valid_prefix) {
        candidates.insert(a_in);
    }

    // Smallest of length L + 1
    int f = (d1 > 0) ? d1 : d2;
    string s_plus = to_string(f) + string(L, '0' + d1);
    candidates.insert(parse128(s_plus));

    // Prefixes for b >= a
    valid_prefix = true;
    for (int i = 0; i < L; ++i) {
        if (!valid_prefix) break;
        int cur = A[i] - '0';
        int y = -1;
        if (d1 > cur) y = d1;
        else if (d2 > cur) y = d2;

        if (y != -1) {
            string cand = A.substr(0, i) + to_string(y) + string(L - 1 - i, '0' + d1);
            candidates.insert(parse128(cand));
        }
        if (cur != d1 && cur != d2) {
            valid_prefix = false;
        }
    }

    __int128 a_128 = a_in;
    __int128 min_diff = -1;
    for (__int128 b : candidates) {
        __int128 diff = (a_128 > b) ? (a_128 - b) : (b - a_128);
        if (min_diff == -1 || diff < min_diff) {
            min_diff = diff;
        }
    }
    
    long long ans = min_diff;
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (cin >> T) {
        while (T--) {
            solve();
        }
    }
    return 0;
}
